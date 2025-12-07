// ColorUtils.cpp
// Student: [Your Name]
// Date: [Current Date]
// Description: Implementation of color utilities

#include "ColorUtils.h"
#include <iostream>
#include <windows.h>

// Define ENABLE_VIRTUAL_TERMINAL_PROCESSING if not already defined
// (for older Windows SDK versions)
#ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
#endif

// Define Colors namespace constants
namespace Colors {
    const char* RESET = "\033[0m";
    const char* GREEN = "\033[32m";
    const char* RED = "\033[31m";
    const char* YELLOW = "\033[33m";
    const char* BLUE = "\033[34m";
    const char* CYAN = "\033[36m";
    const char* BOLD = "\033[1m";
}

void initColors() {
    // Enable ANSI escape sequences in Windows console
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hOut != INVALID_HANDLE_VALUE) {
        DWORD dwMode = 0;
        if (GetConsoleMode(hOut, &dwMode)) {
            dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
            SetConsoleMode(hOut, dwMode);
        }
    }
}

std::ostream& green(std::ostream& os) {
    os << Colors::GREEN;
    return os;
}

std::ostream& red(std::ostream& os) {
    os << Colors::RED;
    return os;
}

std::ostream& yellow(std::ostream& os) {
    os << Colors::YELLOW;
    return os;
}

std::ostream& reset(std::ostream& os) {
    os << Colors::RESET;
    return os;
}

