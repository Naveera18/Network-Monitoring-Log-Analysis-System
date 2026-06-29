#ifndef EXPORTER_H
#define EXPORTER_H

#include <string>
#include "Report.h"

class Exporter
{
public:

    static bool exportReport(const Report& report,
                             const std::string& filename);

    static bool exportCSV(const Report& report,
                          const std::string& filename);
    static bool exportHTML(const Report& report,
                           const std::string& filename);
};

#endif