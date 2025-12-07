// Character.cpp
// Student: [Your Name]
// Date: [Current Date]
// Description: Implementation of Character base class

#include "Character.h"
#include "Constants.h"
#include <algorithm>

Character::Character() 
    : name(""), type(""), health(0), maxHealth(0), 
      alive(false), unconscious(false), permanentlyDead(false),
      dotCount(0), stunRounds(0) {
    for (int i = 0; i < MAX_DOT_EFFECTS; i++) {
        dot[i] = DOTEffect{"", 0, 0, 0};
    }
}

Character::Character(const std::string& name, const std::string& type, int health)
    : name(name), type(type), health(health), maxHealth(health),
      alive(true), unconscious(false), permanentlyDead(false),
      dotCount(0), stunRounds(0) {
    for (int i = 0; i < MAX_DOT_EFFECTS; i++) {
        dot[i] = DOTEffect{"", 0, 0, 0};
    }
}

void Character::setHealth(int h) {
    health = h;
    if (health > maxHealth) health = maxHealth;
    if (health <= 0) {
        health = 0;
        alive = false;
    }
}

void Character::takeDamage(int damage) {
    if (damage < 0) damage = 0;
    health -= damage;
    if (health <= 0) {
        health = 0;
        alive = false;
    }
}

void Character::heal(int amount) {
    if (amount < 0) amount = 0;
    health += amount;
    if (health > maxHealth) health = maxHealth;
    if (health > 0 && !alive && !permanentlyDead) {
        alive = true;
    }
}

void Character::applyDOT() {
    for (int i = 0; i < dotCount; i++) {
        if (dot[i].rounds > 0 && dot[i].currentRound < dot[i].rounds) {
            takeDamage(dot[i].damage);
            dot[i].currentRound++;
        }
    }
    
    // Remove expired DOT effects
    int writeIndex = 0;
    for (int i = 0; i < dotCount; i++) {
        if (dot[i].rounds > 0 && dot[i].currentRound < dot[i].rounds) {
            if (writeIndex != i) {
                dot[writeIndex] = dot[i];
            }
            writeIndex++;
        }
    }
    dotCount = writeIndex;
}

void Character::addDOT(const std::string& type, int damage, int rounds) {
    if (dotCount >= MAX_DOT_EFFECTS) {
        // Replace oldest DOT if array is full
        for (int i = 0; i < dotCount - 1; i++) {
            dot[i] = dot[i + 1];
        }
        dotCount--;
    }
    
    dot[dotCount] = DOTEffect{type, damage, rounds, 0};
    dotCount++;
}

void Character::reduceStun() {
    if (stunRounds > 0) {
        stunRounds--;
    }
}

bool Character::canAct() const {
    return alive && !unconscious && !permanentlyDead && stunRounds == 0;
}

