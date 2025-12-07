// Alien.h
// Student: [Your Name]
// Date: [Current Date]
// Description: Alien character class

#ifndef ALIEN_H
#define ALIEN_H

#include "Character.h"
#include <string>

// Forward declarations
class Human;
class GameEngine;

class Alien : public Character {
private:
    int attackPower;
    int aggression;
    std::string specialAbility;
    int shield; // Aliens can have shield too

public:
    Alien();
    Alien(const std::string& name, const std::string& type, int health,
          int attackPower, int aggression, const std::string& specialAbility);

    // Getters
    int getAttackPower() const { return attackPower; }
    int getAggression() const { return aggression; }
    std::string getSpecialAbility() const { return specialAbility; }
    int getShield() const { return shield; }

    // Setters
    void setShield(int s) { shield = s; if (shield < 0) shield = 0; }

    // Methods
    Human* chooseTarget(Human humans[], int count);
    void performAttack(Human& target, GameEngine& engine);
    void applySpecial(Human& target, GameEngine& engine);
    
    // Override
    void takeTurn(GameEngine& engine) override;
};

#endif // ALIEN_H

