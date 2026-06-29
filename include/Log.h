#ifndef LOG_H
#define LOG_H

#include <string>

struct LogEntry
{
    std::string timestamp;
    std::string sourceIP;
    std::string destinationIP;
    std::string eventType;
    int statusCode;
    std::string message;
};

#endif