#include "../include/RuntimeConfig.h"
#include "../include/Config.h"

#include <fstream>
#include <sstream>
#include <algorithm>

using namespace std;

RuntimeConfig::RuntimeConfig()
{
    excessiveRequestsThreshold = Config::EXCESSIVE_REQUESTS_THRESHOLD;
    failedLoginThreshold = Config::FAILED_LOGIN_THRESHOLD;
    trafficSpikeHourlyThreshold = Config::TRAFFIC_SPIKE_HOURLY_THRESHOLD;

    // default blocked IPs (kept in sync with Analyzer fallback)
    blockedIPs = {"192.168.100.10", "10.10.10.10", "172.16.50.5"};
}

RuntimeConfig& RuntimeConfig::instance()
{
    static RuntimeConfig cfg;
    return cfg;
}

static inline string trim(const string &s)
{
    auto a = s.find_first_not_of(" \t\r\n");
    if (a == string::npos) return "";
    auto b = s.find_last_not_of(" \t\r\n");
    return s.substr(a, b - a + 1);
}

bool RuntimeConfig::loadFromFile(const string& path)
{
    ifstream f(path);
    if (!f.is_open()) return false;

    string line;
    while (getline(f, line))
    {
        line = trim(line);
        if (line.empty() || line[0] == '#') continue;

        auto pos = line.find('=');
        if (pos == string::npos) continue;

        string key = trim(line.substr(0,pos));
        string val = trim(line.substr(pos+1));

        if (key == "EXCESSIVE_REQUESTS_THRESHOLD")
            excessiveRequestsThreshold = stoi(val);
        else if (key == "FAILED_LOGIN_THRESHOLD")
            failedLoginThreshold = stoi(val);
        else if (key == "TRAFFIC_SPIKE_HOURLY_THRESHOLD")
            trafficSpikeHourlyThreshold = stoi(val);
        else if (key == "BLOCKED_IPS")
        {
            blockedIPs.clear();
            stringstream ss(val);
            string ip;
            while (getline(ss, ip, ','))
            {
                ip = trim(ip);
                if (!ip.empty()) blockedIPs.push_back(ip);
            }
        }
    }

    return true;
}
