// GameEngine.h
// Student: [Your Name]
// Date: [Current Date]
// Description: Main game engine managing gameplay

#ifndef GAMEENGINE_H
#define GAMEENGINE_H

#include "Character.h"
#include "Human.h"
#include "Alien.h"
#include "Weapon.h"
#include "Power.h"
#include "Environment.h"
#include "Constants.h"
#include <string>

class GameEngine {
private:
    Human humans[MAX_HUMANS];
    int humanCount;
    Alien aliens[MAX_ALIENS];
    int alienCount;
    Weapon weapons[MAX_WEAPONS];
    int weaponCount;
    Power powers[MAX_POWERS];
    int powerCount;
    EnvironmentArea environments[MAX_ENVIRONMENTS];
    int environmentCount;

    int currentRound;
    int artifactsCollected;
    bool extractionAvailable;
    bool extractionCompleted;
    bool roundWon; // Track if humans won this round
    bool autoMode;
    bool alienDiedThisRound; // Track if alien died this round

    // Helper methods
    void parseHumansFile(const std::string& filename);
    void parseAliensFile(const std::string& filename);
    void parseWeaponsFile(const std::string& filename);
    void parsePowersFile(const std::string& filename);
    void parseEnvironmentFile(const std::string& filename);
    void applyEnvironmentEffects();
    void checkRoundWin();
    void processUnconsciousHumans();

public:
    GameEngine();
    ~GameEngine() = default;

    // File loading
    void loadFiles();

    // Gameplay
    void playGame();
    void playRound();
    bool checkWin();
    bool checkLose();

    // Getters
    Human* getLowestHealthHuman();
    Alien* getLowestHealthAlien();
    Weapon* getWeapon(int id);
    Power* getPower(int id);
    bool canExtract() const;
    bool hasWonRound() const { return roundWon; }
    bool extractionConditionsMet() const;
    bool getExtractionCompleted() const { return extractionCompleted; }
    int getCurrentRound() const { return currentRound; }
    int getArtifactsCollected() const { return artifactsCollected; }

    // Actions
    void attemptExtraction();
    void applyWeaponEffect(const Weapon& weapon, Alien& target);
    void applyWeaponEffect(const Weapon& weapon, Human& target);
    void markAlienDied() { alienDiedThisRound = true; }

    // Setters
    void setAutoMode(bool autoMode) { this->autoMode = autoMode; }
    bool getAutoMode() const { return autoMode; }
};

#endif // GAMEENGINE_H

