// Human.cpp
// Student: [Your Name]
// Date: [Current Date]
// Description: Implementation of Human class

#include "Human.h"
#include "Alien.h"
#include "GameEngine.h"
#include "Utils.h"
#include "ColorUtils.h"
#include <iostream>
#include <cmath>

Human::Human() 
    : Character(), stamina(0), maxStamina(0), shield(0), 
      weaponID(0), powerID(0), powerCooldown(0) {}

Human::Human(const std::string& name, const std::string& type, int health,
             int stamina, int shield, int weaponID, int powerID)
    : Character(name, type, health), stamina(stamina), maxStamina(stamina),
      shield(shield), weaponID(weaponID), powerID(powerID), powerCooldown(0) {}

void Human::setStamina(int s) {
    stamina = s;
    if (stamina > maxStamina) stamina = maxStamina;
    if (stamina < 0) stamina = 0;
    if (stamina == 0 && alive && !unconscious) {
        unconscious = true;
    }
}

void Human::useStamina(int amount) {
    setStamina(stamina - amount);
}

void Human::performAttack(Alien& target, GameEngine& engine) {
    if (!canAct() || !target.isAlive()) return;

    Weapon* weapon = engine.getWeapon(weaponID);
    int damage = 5; // Default melee
    bool hasAmmo = false;

    if (weapon && weapon->ammo > 0) {
        damage = weapon->baseDamage;
        hasAmmo = true;
        weapon->ammo--;
    }

    // Calculate stamina cost
    int staminaCost = static_cast<int>(std::ceil(static_cast<double>(damage) / 10.0));
    useStamina(staminaCost);

    if (!canAct()) {
        std::cout << name << " becomes unconscious from exhaustion!\n";
        return;
    }

    // Apply damage with shield reduction
    int actualDamage = damage - target.getShield();
    if (actualDamage < 0) actualDamage = 0;
    target.takeDamage(actualDamage);

    std::cout << name << " attacks " << target.getName() << " for ";
    std::cout << green << actualDamage << reset << " damage!";
    if (weapon && hasAmmo) {
        std::cout << " (Ammo: " << weapon->ammo << "/" << weapon->maxAmmo << ")";
    }
    std::cout << "\n";

    // Apply weapon special effects
    if (weapon && hasAmmo && weapon->specialEffect != "") {
        engine.applyWeaponEffect(*weapon, target);
    }

    if (!target.isAlive()) {
        std::cout << green << target.getName() << " has been defeated!" << reset << "\n";
        engine.markAlienDied();
    }
}

void Human::usePower(Human& target, GameEngine& engine) {
    if (!canAct() || powerCooldown > 0) {
        if (powerCooldown > 0) {
            std::cout << name << " cannot use power yet (cooldown: " << powerCooldown << " rounds)\n";
        }
        return;
    }

    Power* power = engine.getPower(powerID);
    if (!power) {
        std::cout << name << " has no valid power!\n";
        return;
    }

    int amount = randInt(power->minAmount, power->maxAmount);
    powerCooldown = 3;

    std::cout << yellow << name << " uses " << power->name << "!" << reset << "\n";

    if (power->effect == "RestoreHealth") {
        target.heal(amount);
        std::cout << green << target.getName() << " restored " << amount << " HP!" << reset << "\n";
        target.reviveIfHealed();
    } else if (power->effect == "BoostShield") {
        target.setShield(target.getShield() + amount);
        std::cout << green << target.getName() << " gained " << amount << " shield!" << reset << "\n";
    } else if (power->effect == "Fury") {
        // Extra attack handled in GameEngine
        std::cout << yellow << name << " enters Fury mode!" << reset << "\n";
    } else if (power->effect == "Shockwave") {
        // AOE handled in GameEngine
        std::cout << yellow << name << " unleashes a Shockwave!" << reset << "\n";
    }
}

void Human::applyDOT() {
    Character::applyDOT();
}

void Human::reviveIfHealed() {
    if (unconscious && health > 0) {
        unconscious = false;
        alive = true;
        std::cout << name << " has been revived!\n";
    }
}

void Human::takeTurn(GameEngine& engine) {
    if (!canAct()) {
        reduceStun();
        applyDOT();
        reduceCooldown();
        return;
    }

    reduceStun();
    applyDOT();
    reduceCooldown();

    if (!canAct()) return;

    std::cout << "\n=== " << name << "'s Turn ===\n";
    std::cout << "Health: " << health << "/" << maxHealth 
              << " | Stamina: " << stamina << "/" << maxStamina 
              << " | Shield: " << shield << "\n";

    Alien* target = engine.getLowestHealthAlien();
    
    // Check if extraction is already completed (auto-extracted)
    if (engine.getExtractionCompleted()) {
        std::cout << "\n*** Extraction already completed! Game ending... ***\n";
        return;
    }
    
    // If extraction is available and conditions are met, prioritize extraction
    if (engine.canExtract() && !engine.getExtractionCompleted()) {
        std::cout << "\n*** EXTRACTION AVAILABLE! ***\n";
        std::cout << "All objectives complete! You can extract now.\n";
        if (!target) {
            std::cout << "No enemies remaining - extraction is your only option!\n";
            std::cout << "Actions: [3] Extract Now (REQUIRED)\n";
        } else {
            std::cout << "Actions: [1] Attack (Target: " << target->getName() << ")";
            std::cout << ", [2] Use Power, [3] Extract Now (RECOMMENDED)\n";
        }
        std::cout << "Choice: ";
    } else {
        if (!target) {
            std::cout << "No valid targets!\n";
            // If no targets but extraction available, suggest it
            if (engine.canExtract() && !engine.getExtractionCompleted()) {
                std::cout << "However, extraction is available! Choose [3] to extract.\n";
                std::cout << "Choice: ";
            } else {
                return;
            }
        } else {
            std::cout << "Target: " << target->getName() 
                      << " (HP: " << target->getHealth() << ")\n";
            std::cout << "Actions: [1] Attack, [2] Use Power";
            
            if (engine.canExtract() && !engine.getExtractionCompleted()) {
                std::cout << ", [3] Extract Now";
            }
            std::cout << "\nChoice: ";
        }
    }

    int choice;
    if (engine.getAutoMode()) {
        // Auto mode: if extraction available, choose it; otherwise attack
        if (engine.canExtract() && !engine.getExtractionCompleted()) {
            choice = 3;
            std::cout << "3 (auto - extracting)\n";
        } else {
            choice = 1;
            std::cout << "1 (auto)\n";
        }
    } else {
        std::cin >> choice;
    }

    if (choice == 1) {
        if (target) {
            performAttack(*target, engine);
        } else {
            std::cout << "No valid targets to attack!\n";
        }
    } else if (choice == 2) {
        Human* powerTarget = engine.getLowestHealthHuman();
        if (powerTarget) {
            usePower(*powerTarget, engine);
        } else {
            std::cout << "No valid target for power!\n";
        }
    } else if (choice == 3 && engine.canExtract() && !engine.getExtractionCompleted()) {
        engine.attemptExtraction();
        // Extraction extracts entire team - game will end on next check
        return; // Skip any further processing for this turn
    } else {
        std::cout << "Invalid choice or extraction not available. Skipping turn.\n";
    }
}

