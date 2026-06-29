#include "../include/Parser.h"

#include <fstream>
#include <sstream>
#include <iostream>

#include <algorithm>
#include <iterator>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <queue>

using namespace std;

bool Parser::loadFile(const string& filename)
{
    logs.clear();
    invalidRecords = 0;

    ifstream file(filename);

    if (!file.is_open())
    {
        cout << "Error: Unable to open file.\n";
        return false;
    }

    // Read file line by line to support large files without loading entire file into memory
    string line;

    // Optionally skip header if present (common in CSVs)
    bool firstLine = true;

    while (getline(file, line))
    {
        if (line.empty())
            continue;

        // trim trailing and leading whitespace
        auto l = line.find_first_not_of(" \t\r\n");
        if (l == string::npos)
            continue;

        line = line.substr(l, line.find_last_not_of(" \t\r\n") - l + 1);

        // Detect header by checking non-numeric status field
        if (firstLine)
        {
            firstLine = false;
            // crude check: if line contains "status" or "timestamp" treat as header
            string lower = line;
            transform(lower.begin(), lower.end(), lower.begin(), ::tolower);
            if (lower.find("status") != string::npos || lower.find("timestamp") != string::npos)
                continue;
        }

        LogEntry log;

        if (parseLine(line, log))
        {
            logs.push_back(std::move(log));
        }
        else
        {
            invalidRecords++;
        }
    }

    file.close();

    cout << "\nFile Loaded Successfully!\n";
    cout << "Valid Records   : " << logs.size() << endl;
    cout << "Invalid Records : " << invalidRecords << endl;

    return true;
}

vector<LogEntry>& Parser::getLogs()
{
    return logs;
}

int Parser::getInvalidRecords() const
{
    return invalidRecords;
}

bool Parser::parseLine(const string& line, LogEntry& log)
{
    // Robust CSV parsing supporting quoted fields and escaped quotes
    vector<string> fields;
    fields.reserve(6);

    string cur;
    bool inQuotes = false;
    for (size_t i = 0; i < line.size(); ++i)
    {
        char c = line[i];
        if (c == '"')
        {
            if (inQuotes && i + 1 < line.size() && line[i+1] == '"')
            {
                // escaped quote
                cur.push_back('"');
                ++i;
            }
            else
            {
                inQuotes = !inQuotes;
            }
        }
        else if (c == ',' && !inQuotes)
        {
            fields.push_back(cur);
            cur.clear();
        }
        else
        {
            cur.push_back(c);
        }
    }
    fields.push_back(cur);

    if (fields.size() < 6)
        return false;

    // Trim whitespace from fields
    auto trim = [](string &s){
        size_t a = s.find_first_not_of(" \t\r\n");
        if (a == string::npos) { s.clear(); return; }
        size_t b = s.find_last_not_of(" \t\r\n");
        s = s.substr(a, b - a + 1);
    };

    log.timestamp = fields[0]; trim(log.timestamp);
    log.sourceIP = fields[1]; trim(log.sourceIP);
    log.destinationIP = fields[2]; trim(log.destinationIP);
    log.eventType = fields[3]; trim(log.eventType);
    string status = fields[4]; trim(status);
    log.message = fields[5]; trim(log.message);

    try { log.statusCode = stoi(status); }
    catch (...) { return false; }

    return true;
}

// Multithreaded parser implementation (producer-consumer)
bool Parser::loadFileMT(const string& filename, int workerThreads)
{
    logs.clear();
    invalidRecords = 0;

    ifstream file(filename);

    if (!file.is_open())
    {
        cout << "Error: Unable to open file.\n";
        return false;
    }

    std::mutex mtx;
    std::condition_variable cv;
    std::queue<string> q;
    bool finished = false;

    auto worker = [&]() {
        while (true) {
            string line;
            {
                unique_lock<mutex> lk(mtx);
                cv.wait(lk, [&]{ return !q.empty() || finished; });
                if (q.empty() && finished) break;
                line = std::move(q.front()); q.pop();
            }

            if (line.empty()) continue;

            LogEntry log;
            if (parseLine(line, log))
            {
                lock_guard<mutex> lk(mtx);
                logs.push_back(std::move(log));
            }
            else
            {
                lock_guard<mutex> lk(mtx);
                invalidRecords++;
            }
        }
    };

    // start workers
    vector<thread> workers;
    for (int i = 0; i < workerThreads; ++i)
        workers.emplace_back(worker);

    string line;
    bool firstLine = true;
    while (getline(file, line))
    {
        if (line.empty()) continue;

        auto l = line.find_first_not_of(" \t\r\n");
        if (l == string::npos) continue;
        line = line.substr(l, line.find_last_not_of(" \t\r\n") - l + 1);

        if (firstLine)
        {
            firstLine = false;
            string lower = line;
            transform(lower.begin(), lower.end(), lower.begin(), ::tolower);
            if (lower.find("status") != string::npos || lower.find("timestamp") != string::npos)
                continue;
        }

        {
            lock_guard<mutex> lk(mtx);
            q.push(line);
        }
        cv.notify_one();
    }

    // signal finish
    {
        lock_guard<mutex> lk(mtx);
        finished = true;
    }
    cv.notify_all();

    for (auto &t : workers) if (t.joinable()) t.join();

    file.close();

    cout << "\nFile Loaded Successfully (MT)!\n";
    cout << "Valid Records   : " << logs.size() << endl;
    cout << "Invalid Records : " << invalidRecords << endl;

    return true;
}