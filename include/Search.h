#ifndef SEARCH_H
#define SEARCH_H

#include <vector>
#include <string>
#include "Log.h"

class Search
{
public:
    static std::vector<LogEntry> searchByIP(const std::vector<LogEntry>& logs, const std::string& ip);
    static std::vector<LogEntry> searchByEvent(const std::vector<LogEntry>& logs, const std::string& event);
    static std::vector<LogEntry> searchByTimestamp(const std::vector<LogEntry>& logs, const std::string& time);
    static std::vector<LogEntry> filterErrors(const std::vector<LogEntry>& logs);
    static std::vector<LogEntry> filterSuspicious(const std::vector<LogEntry>& logs);
    static void displayResults(const std::vector<LogEntry>& results);
};

#endif