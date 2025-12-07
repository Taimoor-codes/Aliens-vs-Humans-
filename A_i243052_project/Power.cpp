// Power.cpp
// Student: [Your Name]
// Date: [Current Date]
// Description: Implementation of Power class

#include "Power.h"

Power::Power() 
    : id(0), name(""), effect(""), minAmount(0), maxAmount(0) {}

Power::Power(int id, const std::string& name, const std::string& effect, int minAmount, int maxAmount)
    : id(id), name(name), effect(effect), minAmount(minAmount), maxAmount(maxAmount) {}

