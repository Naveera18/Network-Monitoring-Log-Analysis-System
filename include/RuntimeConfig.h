#ifndef RUNTIMECONFIG_H
#define RUNTIMECONFIG_H

#include <string>
#include <vector>

// Simple runtime configuration loaded from data/config.txt
struct RuntimeConfig
{
    int excessiveRequestsThreshold;
    int failedLoginThreshold;
    int trafficSpikeHourlyThreshold;
    std::vector<std::string> blockedIPs;

    static RuntimeConfig& instance();

    bool loadFromFile(const std::string& path = "data/config.txt");

private:
    RuntimeConfig();
};

#endif
