// Environment.h
// Student: [Your Name]
// Date: [Current Date]
// Description: Environment area data class

#ifndef ENVIRONMENT_H
#define ENVIRONMENT_H

#include <string>

class EnvironmentArea {
public:
    std::string areaName;
    std::string effect;
    int value;

    EnvironmentArea();
    EnvironmentArea(const std::string& areaName, const std::string& effect, int value);
};

#endif // ENVIRONMENT_H

