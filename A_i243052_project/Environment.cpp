// Environment.cpp
// Student: [Your Name]
// Date: [Current Date]
// Description: Implementation of EnvironmentArea class

#include "Environment.h"

EnvironmentArea::EnvironmentArea() 
    : areaName(""), effect(""), value(0) {}

EnvironmentArea::EnvironmentArea(const std::string& areaName, const std::string& effect, int value)
    : areaName(areaName), effect(effect), value(value) {}

