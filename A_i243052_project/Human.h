// Human.h
// Student: [Your Name]
// Date: [Current Date]
// Description: Human character class

#ifndef HUMAN_H
#define HUMAN_H

#include "Character.h"
#include <string>

// Forward declarations
class Alien;
class GameEngine;

class Human : public Character {
private:
    int stamina;
    int maxStamina;
    int shield;
    int weaponID;
    int powerID;
    int powerCooldown;

public:
    Human();
    Human(const std::string& name, const std::string& type, int health, 
          int stamina, int shield, int weaponID, int powerID);

    // Getters
    int getStamina() const { return stamina; }
    int getMaxStamina() const { return maxStamina; }
    int getShield() const { return shield; }
    int getWeaponID() const { return weaponID; }
    int getPowerID() const { return powerID; }
    int getPowerCooldown() const { return powerCooldown; }

    // Setters
    void setStamina(int s);
    void setShield(int s) { shield = s; if (shield < 0) shield = 0; }
    void setPowerCooldown(int c) { powerCooldown = c; if (powerCooldown < 0) powerCooldown = 0; }

    // Methods
    void performAttack(Alien& target, GameEngine& engine);
    void usePower(Human& target, GameEngine& engine);
    void applyDOT();
    void reviveIfHealed();
    void reduceCooldown() { if (powerCooldown > 0) powerCooldown--; }
    void useStamina(int amount);
    
    // Override
    void takeTurn(GameEngine& engine) override;
};

#endif // HUMAN_H

