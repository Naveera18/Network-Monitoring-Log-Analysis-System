#include <cassert>
#include <iostream>

#include "../include/Parser.h"
#include "../include/Analyzer.h"
#include "../include/RuntimeConfig.h"

int main()
{
    Parser parser;
    bool ok = parser.loadFile("data/sample_logs.txt");
    assert(ok && "Parser failed to load sample file");

    auto &logs = parser.getLogs();
    assert((int)logs.size() == 11);
    assert(parser.getInvalidRecords() == 0);

    Analyzer analyzer(logs);
    assert(analyzer.getTotalRequests() == 11);
    assert(analyzer.getUniqueIPs() == 6);

    auto top = analyzer.getTopNIPs(1);
    assert(!top.empty());
    assert(top[0].second == 5);

    // Runtime config
    auto &cfg = RuntimeConfig::instance();
    bool loaded = cfg.loadFromFile("data/config.txt");
    (void)loaded; // optional
    assert(cfg.excessiveRequestsThreshold == 100);
    assert(cfg.failedLoginThreshold == 5);

    std::cout << "All basic tests passed.\n";
    return 0;
}
