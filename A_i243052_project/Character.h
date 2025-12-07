// Character.h
// Student: [Your Name]
// Date: [Current Date]
// Description: Base class for all characters (Humans and Aliens)

#ifndef CHARACTER_H
#define CHARACTER_H

#include <string>
#include "Constants.h"

// Forward declaration
class GameEngine;

// DOT Effect structure
struct DOTEffect {
    std::string type;
    int damage;
    int rounds;
    int currentRound;
};

class Character {
protected:
    std::string name;
    std::string type;
    int health;
    int maxHealth;
    bool alive;
    bool unconscious;
    bool permanentlyDead;
    DOTEffect dot[MAX_DOT_EFFECTS];
    int dotCount;
    int stunRounds;

public:
    Character();
    Character(const std::string& name, const std::string& type, int health);
    virtual ~Character() = default;

    // Getters
    std::string getName() const { return name; }
    std::string getType() const { return type; }
    int getHealth() const { return health; }
    int getMaxHealth() const { return maxHealth; }
    bool isAlive() const { return alive; }
    bool isUnconscious() const { return unconscious; }
    bool isPermanentlyDead() const { return permanentlyDead; }
    int getStunRounds() const { return stunRounds; }

    // Setters
    void setHealth(int h);
    void setAlive(bool a) { alive = a; }
    void setUnconscious(bool u) { unconscious = u; }
    void setPermanentlyDead(bool p) { permanentlyDead = p; }
    void setStunRounds(int s) { stunRounds = s; }

    // Methods
    void takeDamage(int damage);
    void heal(int amount);
    void applyDOT();
    void addDOT(const std::string& type, int damage, int rounds);
    void reduceStun();
    bool canAct() const;

    // Pure virtual - must be implemented by derived classes
    virtual void takeTurn(GameEngine& engine) = 0;
};

#endif // CHARACTER_H

