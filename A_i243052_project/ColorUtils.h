// ColorUtils.h
// Student: [Your Name]
// Date: [Current Date]
// Description: Color output utilities for console

#ifndef COLORUTILS_H
#define COLORUTILS_H

#include <iostream>
#include <windows.h>

// ANSI color codes for Windows console
namespace Colors {
    extern const char* RESET;
    extern const char* GREEN;
    extern const char* RED;
    extern const char* YELLOW;
    extern const char* BLUE;
    extern const char* CYAN;
    extern const char* BOLD;
}

// Initialize Windows console for ANSI colors
void initColors();

// Colored output functions
std::ostream& green(std::ostream& os);
std::ostream& red(std::ostream& os);
std::ostream& yellow(std::ostream& os);
std::ostream& reset(std::ostream& os);

#endif // COLORUTILS_H

