// Power.h
// Student: [Your Name]
// Date: [Current Date]
// Description: Superpower data class

#ifndef POWER_H
#define POWER_H

#include <string>

class Power {
public:
    int id;
    std::string name;
    std::string effect;
    int minAmount;
    int maxAmount;

    Power();
    Power(int id, const std::string& name, const std::string& effect, int minAmount, int maxAmount);
};

#endif // POWER_H

