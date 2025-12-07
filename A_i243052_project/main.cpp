// main.cpp
// Student: [Your Name]
// Date: [Current Date]
// Description: Main entry point for Humans vs Aliens game

#include "GameEngine.h"
#include "Utils.h"
#include "ColorUtils.h"
#include <iostream>
#include <string>

void printUsage(const char* programName) {
    std::cout << "Usage: " << programName << " [--auto] [--seed N]\n";
    std::cout << "  --auto    : Run in automatic mode (no user input)\n";
    std::cout << "  --seed N  : Set random seed to N\n";
}

int main(int argc, char* argv[]) {
    bool autoMode = false;
    int seed = -1;

    // Parse command line arguments
    for (int i = 1; i < argc; i++) {
        std::string arg = argv[i];
        if (arg == "--auto") {
            autoMode = true;
        } else if (arg == "--seed" && i + 1 < argc) {
            seed = std::stoi(argv[++i]);
        } else if (arg == "--help" || arg == "-h") {
            printUsage(argv[0]);
            return 0;
        }
    }

    // Initialize random number generator
    initRandom(seed);

    // Initialize color support
    initColors();

    // Create and run game
    GameEngine game;
    game.setAutoMode(autoMode);
    game.playGame();

    return 0;
}

