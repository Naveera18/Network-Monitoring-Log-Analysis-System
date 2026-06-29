#ifndef ANALYZER_H
#define ANALYZER_H

#include <vector>
#include <unordered_map>
#include <string>
#include "Log.h"
#include "Alert.h"

class Analyzer
{
public:
    Analyzer(std::vector<LogEntry>& logData);

    void analyze();
    void detectThreats();

    int getTotalRequests();
    int getUniqueIPs();

    std::unordered_map<std::string,int> getIPFrequency();
    std::unordered_map<std::string,int> getErrorFrequency();
    std::vector<std::pair<std::string,int>> getTopNIPs(int n = 5);
    std::unordered_map<std::string,int> getStatusCodeFrequency();
    std::unordered_map<std::string,int> getRequestsPerHour();

    std::vector<Alert>& getAlerts();

private:
    std::vector<LogEntry>* logs;
    std::vector<Alert> alerts;
};

#endif
