#ifndef DASHBOARD_H
#define DASHBOARD_H

#include <memory>
#include <string>
#include <thread>
#include <atomic>
#include <chrono>
#include "Parser.h"
#include "Analyzer.h"
#include "Search.h"
#include "Report.h"

class Dashboard
{
public:
    Dashboard();
    ~Dashboard();
    void run();

private:
    Parser parser;
    std::unique_ptr<Analyzer> analyzer;

    void displayMenu();
    void loadLogs();
    void showStatistics();
    void searchLogs();
    void viewAlerts();
    void generateReport();
    void startScheduledAnalysis(int intervalSeconds = 60);
    void stopScheduledAnalysis();

private:
    std::thread schedulerThread;
    std::atomic<bool> schedulerRunning;
    int schedulerIntervalSeconds = 60;
};

#endif