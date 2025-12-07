// Utils.cpp
// Student: [Your Name]
// Date: [Current Date]
// Description: Implementation of utility functions

#include "Utils.h"
#include <cstdlib>
#include <ctime>

void initRandom(int seed) {
    if (seed == -1) {
        srand(static_cast<unsigned int>(time(nullptr)));
    } else {
        srand(static_cast<unsigned int>(seed));
    }
}

int randInt(int low, int high) {
    if (low > high) {
        int temp = low;
        low = high;
        high = temp;
    }
    return low + (rand() % (high - low + 1));
}

bool chance(int percent) {
    if (percent <= 0) return false;
    if (percent >= 100) return true;
    return (rand() % 100) < percent;
}

