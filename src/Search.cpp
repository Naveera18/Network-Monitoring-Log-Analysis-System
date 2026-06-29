#include "../include/Search.h"

#include <algorithm>

using namespace std;

// Search by Source IP
vector<LogEntry> Search::searchByIP(
    const vector<LogEntry>& logs,
    const string& ip)
{
    vector<LogEntry> results;

    for (const auto& log : logs)
    {
        if (log.sourceIP == ip)
        {
            results.push_back(log);
        }
    }

    return results;
}

// Search by Event Type
vector<LogEntry> Search::searchByEvent(
    const vector<LogEntry>& logs,
    const string& event)
{
    vector<LogEntry> results;

    for (const auto& log : logs)
    {
        if (log.eventType == event)
        {
            results.push_back(log);
        }
    }

    return results;
}

// Search by Timestamp
vector<LogEntry> Search::searchByTimestamp(
    const vector<LogEntry>& logs,
    const string& time)
{
    vector<LogEntry> results;

    for (const auto& log : logs)
    {
        if (log.timestamp.find(time) != string::npos)
        {
            results.push_back(log);
        }
    }

    return results;
}

// Filter Error Records
vector<LogEntry> Search::filterErrors(
    const vector<LogEntry>& logs)
{
    vector<LogEntry> results;

    for (const auto& log : logs)
    {
        if (log.statusCode >= 400)
        {
            results.push_back(log);
        }
    }

    return results;
}

vector<LogEntry> Search::filterSuspicious(
          const vector<LogEntry>& logs)
      {
          vector<LogEntry> results;
      
          for (const auto& log : logs)
          {
              if (log.eventType == "LOGIN_FAILED" ||
                  log.statusCode >= 400)
              {
                  results.push_back(log);
              }
          }
      
          return results;
      }

      #include <iostream>

void Search::displayResults(
    const vector<LogEntry>& results)
{
    if (results.empty())
    {
        cout << "\nNo matching records found.\n";
        return;
    }

    cout << "\n=========================================\n";

    for (const auto& log : results)
    {
        cout << "Timestamp : "
             << log.timestamp << endl;

        cout << "Source IP : "
             << log.sourceIP << endl;

        cout << "Destination IP : "
             << log.destinationIP << endl;

        cout << "Event : "
             << log.eventType << endl;

        cout << "Status : "
             << log.statusCode << endl;

        cout << "Message : "
             << log.message << endl;

        cout << "-----------------------------------------\n";
    }
}