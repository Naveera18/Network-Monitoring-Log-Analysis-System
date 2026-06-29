#include "../include/Analyzer.h"
#include "../include/Config.h"
#include "../include/RuntimeConfig.h"
#include <fstream>

#include <iostream>
#include <unordered_set>
#include <algorithm>

using namespace std;

Analyzer::Analyzer(vector<LogEntry>& logData)
{
    logs = &logData;
}

int Analyzer::getTotalRequests()
{
    return logs->size();
}

int Analyzer::getUniqueIPs()
{
    unordered_set<string> ips;

    for (const auto& log : *logs)
        ips.insert(log.sourceIP);

    return ips.size();
}

unordered_map<string, int> Analyzer::getIPFrequency()
{
    unordered_map<string, int> frequency;

    for (const auto& log : *logs)
        frequency[log.sourceIP]++;

    return frequency;
}

unordered_map<string, int> Analyzer::getErrorFrequency()
{
    unordered_map<string, int> errors;

    for (const auto& log : *logs)
    {
        if (log.statusCode >= 400)
            errors[log.sourceIP]++;
    }

    return errors;
}

vector<pair<string,int>> Analyzer::getTopNIPs(int n)
{
    auto freq = getIPFrequency();

    vector<pair<string,int>> vec;

    for (auto &p : freq)
        vec.emplace_back(p.first, p.second);

    sort(vec.begin(), vec.end(), [](const auto &a, const auto &b){
        return a.second > b.second;
    });

    if ((int)vec.size() > n)
        vec.resize(n);

    return vec;
}

unordered_map<string,int> Analyzer::getStatusCodeFrequency()
{
    unordered_map<string,int> statusFreq;

    for (const auto &log : *logs)
    {
        statusFreq[to_string(log.statusCode)]++;
    }

    return statusFreq;
}

unordered_map<string,int> Analyzer::getRequestsPerHour()
{
    unordered_map<string,int> hourly;

    for (const auto &log : *logs)
    {
        if (log.timestamp.size() >= 13)
        {
            string hour = log.timestamp.substr(0,13); // YYYY-MM-DDTHH
            hourly[hour]++;
        }
    }

    return hourly;
}

vector<Alert>& Analyzer::getAlerts()
{
    return alerts;
}

void Analyzer::analyze()
{
    cout << "\n========== NETWORK STATISTICS ==========\n";

    cout << "Total Requests : " << getTotalRequests() << endl;
    cout << "Unique IPs     : " << getUniqueIPs() << endl;

    auto ipFreq = getIPFrequency();

    string mostActiveIP;
    int highest = 0;

    for (const auto& entry : ipFreq)
    {
        if (entry.second > highest)
        {
            highest = entry.second;
            mostActiveIP = entry.first;
        }
    }

    cout << "Most Active IP : " << mostActiveIP
         << " (" << highest << " requests)\n";

    cout << "\n----- Request Frequency -----\n";

    for (const auto& entry : ipFreq)
    {
        cout << entry.first << " : "
             << entry.second << endl;
    }

    cout << "\n----- Error Frequency -----\n";

    auto errorFreq = getErrorFrequency();

    if (errorFreq.empty())
    {
        cout << "No errors detected.\n";
    }
    else
    {
        for (const auto& entry : errorFreq)
        {
            cout << entry.first
                 << " : "
                 << entry.second
                 << endl;
        }
    }
}

void Analyzer::detectThreats()
{
    alerts.clear();

    unordered_map<string,int> requestCount;
    unordered_map<string,int> failedLogins;
    unordered_map<string,int> hourlyTraffic;

    // Load runtime configuration (overrides defaults if data/config.txt exists)
    RuntimeConfig::instance().loadFromFile("data/config.txt");
    auto blockedIPs = RuntimeConfig::instance().blockedIPs;

    int alertID = 1;

    // track unique alerts (type + ip) to avoid duplicates
    unordered_set<string> seenAlerts;

    for(const auto& log : *logs)
    {
        requestCount[log.sourceIP]++;

        if(log.eventType == "LOGIN_FAILED")
            failedLogins[log.sourceIP]++;

        string hour = log.timestamp.substr(0,13);

        hourlyTraffic[hour]++;
    }

    // Excessive Requests

    for(const auto& item : requestCount)
    {
        if(item.second > RuntimeConfig::instance().excessiveRequestsThreshold)
        {
            Alert alert;

            alert.id = alertID++;

            alert.type = "Excessive Requests";

            alert.severity = "HIGH";

            alert.description =
                item.first +
                " generated more than 100 requests.";

            alert.timestamp = "Current Analysis";

            string key = alert.type + "|" + item.first;
            if (seenAlerts.insert(key).second)
                alerts.push_back(alert);
        }
    }

    // Failed Logins

    for(const auto& item : failedLogins)
    {
        if(item.second >= RuntimeConfig::instance().failedLoginThreshold)
        {
            Alert alert;

            alert.id = alertID++;

            alert.type = "Failed Login Attempts";

            alert.severity = "HIGH";

            alert.description =
                item.first +
                " failed login "
                + to_string(item.second)
                + " times.";

            alert.timestamp = "Current Analysis";

            string key = alert.type + "|" + item.first;
            if (seenAlerts.insert(key).second)
                alerts.push_back(alert);
        }
    }

    // Blocked IP Detection

    for(const auto& log : *logs)
    {
        if(find(blockedIPs.begin(), blockedIPs.end(), log.sourceIP) != blockedIPs.end())
        {
            Alert alert;

            alert.id = alertID++;

            alert.type = "Blocked IP";

            alert.severity = "CRITICAL";

            alert.description = "Traffic detected from blocked IP " + log.sourceIP;

            alert.timestamp = log.timestamp;

            string key = alert.type + "|" + log.sourceIP;
            if (seenAlerts.insert(key).second)
                alerts.push_back(alert);
        }
    }

    // Traffic Spike Detection

    for(const auto& hour : hourlyTraffic)
    {
        if(hour.second > RuntimeConfig::instance().trafficSpikeHourlyThreshold)
        {
            Alert alert;

            alert.id = alertID++;

            alert.type = "Traffic Spike";

            alert.severity = "MEDIUM";

            alert.description =
                "High traffic detected during "
                + hour.first
                + ":00";

            alert.timestamp = hour.first;

            alerts.push_back(alert);
        }
    }

    // Display Alerts

    cout << "\n========== SECURITY ALERTS ==========\n";

    if(alerts.empty())
    {
        cout << "No suspicious activity detected.\n";
        return;
    }

    for(const auto& alert : alerts)
    {
        cout << "\nAlert ID : "
             << alert.id
             << endl;

        cout << "Type     : "
             << alert.type
             << endl;

        cout << "Severity : "
             << alert.severity
             << endl;

        cout << "Details  : "
             << alert.description
             << endl;

        cout << "Time     : "
             << alert.timestamp
             << endl;
    }
}