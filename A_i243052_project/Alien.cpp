// Alien.cpp
// Student: [Your Name]
// Date: [Current Date]
// Description: Implementation of Alien class

#include "Alien.h"
#include "Human.h"
#include "GameEngine.h"
#include "Utils.h"
#include "ColorUtils.h"
#include <iostream>
#include <climits>

Alien::Alien() 
    : Character(), attackPower(0), aggression(0), specialAbility(""), shield(0) {}

Alien::Alien(const std::string& name, const std::string& type, int health,
             int attackPower, int aggression, const std::string& specialAbility)
    : Character(name, type, health), attackPower(attackPower), 
      aggression(aggression), specialAbility(specialAbility), shield(0) {}

Human* Alien::chooseTarget(Human humans[], int count) {
    Human* bestTarget = nullptr;
    int lowestHealth = INT_MAX;

    for (int i = 0; i < count; i++) {
        if (humans[i].isAlive() && !humans[i].isUnconscious() && 
            !humans[i].isPermanentlyDead()) {
            if (humans[i].getHealth() < lowestHealth) {
                lowestHealth = humans[i].getHealth();
                bestTarget = &humans[i];
            }
        }
    }

    return bestTarget;
}

void Alien::performAttack(Human& target, GameEngine& engine) {
    if (!canAct() || !target.isAlive() || target.isUnconscious()) return;

    int damage = attackPower;
    bool useSpecial = false;

    // Check for special ability
    if (specialAbility != "" && chance(25)) {
        useSpecial = true;
    }

    if (useSpecial) {
        applySpecial(target, engine);
        return;
    }

    // Normal attack
    int actualDamage = damage - target.getShield();
    if (actualDamage < 0) actualDamage = 0;
    target.takeDamage(actualDamage);

    std::cout << name << " attacks " << target.getName() << " for ";
    std::cout << red << actualDamage << reset << " damage!\n";

    if (!target.isAlive()) {
        std::cout << red << target.getName() << " has been defeated!" << reset << "\n";
    }
}

void Alien::applySpecial(Human& target, GameEngine& engine) {
    if (specialAbility == "CriticalStrike") {
        int damage = static_cast<int>(attackPower * 1.5);
        // Ignores shield
        target.takeDamage(damage);
        std::cout << yellow << name << " uses CriticalStrike on " << target.getName() 
                  << " for " << red << damage << reset << yellow 
                  << " damage (ignores shield)!" << reset << "\n";
    } else if (specialAbility == "PoisonSpit") {
        target.addDOT("Poison", 5, 3);
        std::cout << yellow << name << " uses PoisonSpit on " << target.getName() 
                  << " (5 HP/round for 3 rounds)!" << reset << "\n";
    } else if (specialAbility == "NeuroShock") {
        target.useStamina(20);
        if (chance(20)) {
            target.setStunRounds(1);
            std::cout << yellow << name << " uses NeuroShock on " << target.getName() 
                      << " (stunned for 1 round)!" << reset << "\n";
        } else {
            std::cout << yellow << name << " uses NeuroShock on " << target.getName() 
                      << " (-20 stamina)!" << reset << "\n";
        }
    } else {
        // Default attack if special ability unknown
        performAttack(target, engine);
    }
}

void Alien::takeTurn(GameEngine& engine) {
    if (!canAct()) {
        reduceStun();
        applyDOT();
        return;
    }

    reduceStun();
    applyDOT();

    if (!canAct()) return;

    Human* target = engine.getLowestHealthHuman();
    if (!target) {
        std::cout << name << " has no valid targets!\n";
        return;
    }

    performAttack(*target, engine);
}

