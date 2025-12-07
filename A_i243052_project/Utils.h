// Utils.h
// Student: [Your Name]
// Date: [Current Date]
// Description: Utility functions for random number generation

#ifndef UTILS_H
#define UTILS_H

// Initialize random seed (call once at program start)
void initRandom(int seed = -1);

// Generate random integer in range [low, high] (inclusive)
int randInt(int low, int high);

// Return true with given percentage chance (0-100)
bool chance(int percent);

#endif // UTILS_H

