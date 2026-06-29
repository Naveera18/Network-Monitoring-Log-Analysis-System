#ifndef REPORT_H
#define REPORT_H

#include <vector>
#include <string>
#include "Alert.h"

class Report
{
public:

    std::string generatedDate;

    std::string activitySummary;

    std::string securityFindings;

    std::string recommendations;

    std::vector<Alert> alerts;
};

#endif