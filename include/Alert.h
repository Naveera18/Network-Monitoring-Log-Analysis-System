#ifndef ALERT_H
#define ALERT_H

#include <string>

struct Alert
{
    int id;
    std::string type;
    std::string severity;
    std::string description;
    std::string timestamp;
};

#endif