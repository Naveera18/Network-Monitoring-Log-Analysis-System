#ifndef PARSER_H
#define PARSER_H

#include <vector>
#include <string>
#include "Log.h"

class Parser
{
private:

    std::vector<LogEntry> logs;

public:

    bool loadFile(const std::string& filename);
    // Multithreaded parser: producer-consumer. Optional bonus feature.
    bool loadFileMT(const std::string& filename, int workerThreads = 4);

    std::vector<LogEntry>& getLogs();

    int getInvalidRecords() const;

private:

    int invalidRecords = 0;

    bool parseLine(const std::string& line, LogEntry& log);
};

#endif