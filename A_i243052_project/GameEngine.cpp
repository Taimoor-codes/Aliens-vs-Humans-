// GameEngine.cpp
// Student: [Your Name]
// Date: [Current Date]
// Description: Implementation of GameEngine class

#include "GameEngine.h"
#include "Utils.h"
#include "ColorUtils.h"
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <climits>
#include <cmath>

GameEngine::GameEngine() 
    : humanCount(0), alienCount(0), weaponCount(0), powerCount(0), environmentCount(0),
      currentRound(0), artifactsCollected(0), extractionAvailable(false),
      extractionCompleted(false), roundWon(false), autoMode(false), alienDiedThisRound(false) {}

void GameEngine::loadFiles() {
    parseHumansFile("humans.txt");
    parseAliensFile("aliens.txt");
    parseWeaponsFile("weapons.txt");
    parsePowersFile("superpowers.txt");
    parseEnvironmentFile("environment.txt");
}

void GameEngine::parseHumansFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Warning: Could not open " << filename << "\n";
        return;
    }

    std::string line;
    humanCount = 0;

    while (std::getline(file, line) && humanCount < MAX_HUMANS) {
        if (line.empty() || line[0] == '#') continue;

        std::istringstream iss(line);
        std::string name, type;
        int health, stamina, shield, weaponID, powerID;

        if (iss >> name >> type >> health >> stamina >> shield >> weaponID >> powerID) {
            humans[humanCount] = Human(name, type, health, stamina, shield, weaponID, powerID);
            humanCount++;
        } else {
            std::cerr << "Warning: Malformed line in " << filename << ": " << line << "\n";
        }
    }

    file.close();
}

void GameEngine::parseAliensFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Warning: Could not open " << filename << "\n";
        return;
    }

    std::string line;
    alienCount = 0;

    while (std::getline(file, line) && alienCount < MAX_ALIENS) {
        if (line.empty() || line[0] == '#') continue;

        std::istringstream iss(line);
        std::string name, type, specialAbility;
        int health, attackPower, aggression;

        if (iss >> name >> type >> health >> attackPower >> aggression >> specialAbility) {
            aliens[alienCount] = Alien(name, type, health, attackPower, aggression, specialAbility);
            alienCount++;
        } else {
            std::cerr << "Warning: Malformed line in " << filename << ": " << line << "\n";
        }
    }

    file.close();
}

void GameEngine::parseWeaponsFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Warning: Could not open " << filename << "\n";
        return;
    }

    std::string line;
    weaponCount = 0;

    while (std::getline(file, line) && weaponCount < MAX_WEAPONS) {
        if (line.empty() || line[0] == '#') continue;

        std::istringstream iss(line);
        int id, baseDamage, ammo, range;
        std::string name, type, specialEffect;

        if (iss >> id >> name >> type >> baseDamage >> ammo >> range >> specialEffect) {
            weapons[weaponCount] = Weapon(id, name, type, baseDamage, ammo, range, specialEffect);
            weaponCount++;
        } else {
            std::cerr << "Warning: Malformed line in " << filename << ": " << line << "\n";
        }
    }

    file.close();
}

void GameEngine::parsePowersFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Warning: Could not open " << filename << "\n";
        return;
    }

    std::string line;
    powerCount = 0;

    while (std::getline(file, line) && powerCount < MAX_POWERS) {
        if (line.empty() || line[0] == '#') continue;

        std::istringstream iss(line);
        int id, minAmount, maxAmount;
        std::string name, effect;

        if (iss >> id >> name >> effect >> minAmount >> maxAmount) {
            powers[powerCount] = Power(id, name, effect, minAmount, maxAmount);
            powerCount++;
        } else {
            std::cerr << "Warning: Malformed line in " << filename << ": " << line << "\n";
        }
    }

    file.close();
}

void GameEngine::parseEnvironmentFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Warning: Could not open " << filename << "\n";
        return;
    }

    std::string line;
    environmentCount = 0;

    while (std::getline(file, line) && environmentCount < MAX_ENVIRONMENTS) {
        if (line.empty() || line[0] == '#') continue;

        std::istringstream iss(line);
        std::string areaName, effect;
        int value;

        if (iss >> areaName >> effect >> value) {
            environments[environmentCount] = EnvironmentArea(areaName, effect, value);
            environmentCount++;
        } else {
            std::cerr << "Warning: Malformed line in " << filename << ": " << line << "\n";
        }
    }

    file.close();
}

Human* GameEngine::getLowestHealthHuman() {
    Human* best = nullptr;
    int lowestHealth = INT_MAX;

    for (int i = 0; i < humanCount; i++) {
        if (humans[i].isAlive() && !humans[i].isUnconscious() && 
            !humans[i].isPermanentlyDead()) {
            if (humans[i].getHealth() < lowestHealth) {
                lowestHealth = humans[i].getHealth();
                best = &humans[i];
            }
        }
    }

    return best;
}

Alien* GameEngine::getLowestHealthAlien() {
    Alien* best = nullptr;
    int lowestHealth = INT_MAX;

    for (int i = 0; i < alienCount; i++) {
        if (aliens[i].isAlive()) {
            if (aliens[i].getHealth() < lowestHealth) {
                lowestHealth = aliens[i].getHealth();
                best = &aliens[i];
            }
        }
    }

    return best;
}

Weapon* GameEngine::getWeapon(int id) {
    for (int i = 0; i < weaponCount; i++) {
        if (weapons[i].id == id) {
            return &weapons[i];
        }
    }
    return nullptr;
}

Power* GameEngine::getPower(int id) {
    for (int i = 0; i < powerCount; i++) {
        if (powers[i].id == id) {
            return &powers[i];
        }
    }
    return nullptr;
}

void GameEngine::applyWeaponEffect(const Weapon& weapon, Alien& target) {
    if (weapon.specialEffect == "Burn") {
        target.addDOT("Burn", 5, 2);
        std::cout << yellow << "Burn effect applied! (5 HP/round for 2 rounds)" << reset << "\n";
    } else if (weapon.specialEffect == "Shock") {
        target.setShield(target.getShield() - 10);
        if (target.getShield() < 0) target.setShield(0);
        if (chance(20)) {
            target.setStunRounds(1);
            std::cout << yellow << "Shock effect: -10 shield, stunned for 1 round!" << reset << "\n";
        } else {
            std::cout << yellow << "Shock effect: -10 shield!" << reset << "\n";
        }
    } else if (weapon.specialEffect == "Stun") {
        target.setStunRounds(1);
        std::cout << yellow << "Stun effect applied!" << reset << "\n";
    } else if (weapon.specialEffect == "Critical") {
        if (chance(25)) {
            int extraDamage = static_cast<int>(weapon.baseDamage * 0.5);
            target.takeDamage(extraDamage);
            std::cout << yellow << "Critical hit! Extra " << green << extraDamage 
                      << reset << yellow << " damage!" << reset << "\n";
        }
    } else if (weapon.specialEffect == "Heal") {
        // Heal self (find human with this weapon)
        for (int i = 0; i < humanCount; i++) {
            if (humans[i].getWeaponID() == weapon.id) {
                humans[i].heal(weapon.baseDamage);
                std::cout << green << humans[i].getName() << " healed for " 
                          << weapon.baseDamage << " HP!" << reset << "\n";
                break;
            }
        }
    }
}

void GameEngine::applyWeaponEffect(const Weapon& weapon, Human& target) {
    // Similar to Alien version
    if (weapon.specialEffect == "Burn") {
        target.addDOT("Burn", 5, 2);
    } else if (weapon.specialEffect == "Shock") {
        target.setShield(target.getShield() - 10);
        if (target.getShield() < 0) target.setShield(0);
        if (chance(20)) {
            target.setStunRounds(1);
        }
    } else if (weapon.specialEffect == "Stun") {
        target.setStunRounds(1);
    }
}

void GameEngine::applyEnvironmentEffects() {
    for (int i = 0; i < environmentCount; i++) {
        const EnvironmentArea& env = environments[i];
        
        if (env.effect == "Health+") {
            for (int j = 0; j < humanCount; j++) {
                if (humans[j].isAlive()) {
                    humans[j].heal(env.value);
                }
            }
            for (int j = 0; j < alienCount; j++) {
                if (aliens[j].isAlive()) {
                    aliens[j].heal(env.value);
                }
            }
        } else if (env.effect == "Health-") {
            for (int j = 0; j < humanCount; j++) {
                if (humans[j].isAlive()) {
                    int newHealth = humans[j].getHealth() - env.value;
                    if (newHealth < 1) newHealth = 1; // Never kill below 1 HP
                    humans[j].setHealth(newHealth);
                }
            }
            for (int j = 0; j < alienCount; j++) {
                if (aliens[j].isAlive()) {
                    int newHealth = aliens[j].getHealth() - env.value;
                    if (newHealth < 1) newHealth = 1;
                    aliens[j].setHealth(newHealth);
                }
            }
        } else if (env.effect == "Stamina+") {
            for (int j = 0; j < humanCount; j++) {
                if (humans[j].isAlive()) {
                    humans[j].setStamina(humans[j].getStamina() + env.value);
                }
            }
        } else if (env.effect == "Ammo+") {
            for (int j = 0; j < humanCount; j++) {
                Weapon* weapon = getWeapon(humans[j].getWeaponID());
                if (weapon && humans[j].isAlive()) {
                    weapon->ammo += env.value;
                    if (weapon->ammo > weapon->maxAmmo) weapon->ammo = weapon->maxAmmo;
                }
            }
        } else if (env.effect == "FallDamage") {
            for (int j = 0; j < humanCount; j++) {
                if (humans[j].isAlive()) {
                    int newHealth = humans[j].getHealth() - env.value;
                    if (newHealth < 1) newHealth = 1;
                    humans[j].setHealth(newHealth);
                }
            }
            for (int j = 0; j < alienCount; j++) {
                if (aliens[j].isAlive()) {
                    int newHealth = aliens[j].getHealth() - env.value;
                    if (newHealth < 1) newHealth = 1;
                    aliens[j].setHealth(newHealth);
                }
            }
        }
    }
}

void GameEngine::checkRoundWin() {
    roundWon = false;
    bool humanAlive = false;

    // Check if an alien died this round (not just if any alien is dead)
    bool alienDied = alienDiedThisRound;

    for (int i = 0; i < humanCount; i++) {
        if (humans[i].isAlive() && !humans[i].isPermanentlyDead()) {
            humanAlive = true;
            break;
        }
    }

    roundWon = alienDied && humanAlive;
}

void GameEngine::processUnconsciousHumans() {
    for (int i = 0; i < humanCount; i++) {
        if (humans[i].isUnconscious() && !humans[i].isPermanentlyDead()) {
            // Check if healed this round
            if (humans[i].getHealth() > 0) {
                humans[i].reviveIfHealed();
            } else {
                // Not revived, becomes permanently dead
                humans[i].setPermanentlyDead(true);
                std::cout << humans[i].getName() << " has died permanently.\n";
            }
        }
    }
}

void GameEngine::playRound() {
    currentRound++;
    roundWon = false;
    alienDiedThisRound = false;

    // Track which aliens were alive at start of round
    bool aliensAliveAtStart[MAX_ALIENS];
    for (int i = 0; i < alienCount; i++) {
        aliensAliveAtStart[i] = aliens[i].isAlive();
    }

    std::cout << "\n========== ROUND " << currentRound << " ==========\n";

    // Turn order: Human[0] -> Alien[0] -> Human[1] -> Alien[1] -> ...
    int maxPairs = (humanCount > alienCount) ? humanCount : alienCount;

    for (int i = 0; i < maxPairs; i++) {
        // Check win/lose conditions before each turn to prevent infinite loops
        if (checkWin() || checkLose()) {
            return;
        }

        // Human turn
        if (i < humanCount && humans[i].canAct()) {
            humans[i].takeTurn(*this);
        } else if (i < humanCount) {
            humans[i].reduceStun();
            humans[i].applyDOT();
            humans[i].reduceCooldown();
        }

        // Check win/lose conditions after human turn
        if (checkWin() || checkLose()) {
            return;
        }
        
        // Check if extraction was just completed (manual extraction) - skip remaining turns
        if (extractionCompleted && extractionConditionsMet()) {
            std::cout << "\n*** Extraction initiated! All remaining humans are being extracted... ***\n";
            // Skip all remaining human and alien turns
            for (int j = i + 1; j < humanCount; j++) {
                if (humans[j].isAlive() && !humans[j].isPermanentlyDead()) {
                    std::cout << humans[j].getName() << " extracted!\n";
                }
            }
            return; // Will trigger win check at end of round
        }

        // Alien turn
        if (i < alienCount && aliens[i].canAct()) {
            aliens[i].takeTurn(*this);
        } else if (i < alienCount) {
            aliens[i].reduceStun();
            aliens[i].applyDOT();
        }

        // Check win/lose conditions after alien turn
        if (checkWin() || checkLose()) {
            return;
        }
        
        // Check if extraction was just completed (manual extraction)
        if (extractionCompleted && extractionConditionsMet()) {
            return; // Will trigger win check at end of round
        }
    }

    // Process unconscious humans
    processUnconsciousHumans();
    
    // Check lose condition after processing unconscious humans (if human dies)
    if (checkLose()) {
        return;
    }

    // Check if any alien that was alive at start of round is now dead
    for (int i = 0; i < alienCount; i++) {
        if (aliensAliveAtStart[i] && !aliens[i].isAlive()) {
            alienDiedThisRound = true;
            break;
        }
    }

    // Check if round was won
    checkRoundWin();

    // Artifact collection (55% chance if round won)
    if (roundWon) {
        if (artifactsCollected >= 3) {
            std::cout << "\n*** All artifacts collected! (" << artifactsCollected << "/3) ***\n";
        } else if (chance(55)) {
            artifactsCollected++;
            std::cout << "\n*** Artifact collected! Total: " << artifactsCollected << "/3 ***\n";
        } else {
            std::cout << "\n*** Round won but no artifact found this time. ***\n";
        }
    }

    // Apply environment effects at end of round
    applyEnvironmentEffects();

    // Extraction becomes available after round 6
    if (currentRound >= 6) {
        extractionAvailable = true;
    }

    std::cout << "\n=== End of Round " << currentRound << " ===\n";
    std::cout << "Artifacts: " << artifactsCollected << "/3\n";
    std::cout << "Extraction Available: " << (extractionAvailable ? "Yes" : "No") << "\n";
    
    // Special logic for round 6 and 7: Auto-extract if conditions are met
    if (currentRound == 6 && roundWon && artifactsCollected >= 3 && extractionConditionsMet() && !extractionCompleted) {
        std::cout << "\n*** Round 6 Complete! All artifacts collected! Auto-extracting entire team... ***\n";
        extractionCompleted = true;
        std::cout << "*** EXTRACTION SUCCESSFUL! All humans extracted! ***\n";
    } else if (currentRound == 7 && roundWon && artifactsCollected >= 3 && extractionConditionsMet() && !extractionCompleted) {
        std::cout << "\n*** Round 7 Complete! All artifacts collected! Auto-extracting entire team... ***\n";
        extractionCompleted = true;
        std::cout << "*** EXTRACTION SUCCESSFUL! All humans extracted! ***\n";
    } else if (extractionAvailable && currentRound >= 6 && extractionConditionsMet() && !extractionCompleted) {
        // Show extraction available message
        std::cout << "\n*** EXTRACTION READY! All conditions met! ***\n";
        std::cout << "You can extract on your next turn by choosing option [3]\n";
    }
    
    // RECURSIVE BASE CASES: Check win/lose conditions - if true, stop recursion
    if (checkWin()) {
        std::cout << "\n*** VICTORY! Humans have won! ***\n";
        return; // Base case: Win condition met, stop recursion
    }

    if (checkLose()) {
        std::cout << "\n*** DEFEAT! All humans have perished! ***\n";
        return; // Base case: Lose condition met, stop recursion
    }
    
    // If extraction was completed, game should end
    if (extractionCompleted && extractionConditionsMet()) {
        std::cout << "\n*** VICTORY! Humans have won! ***\n";
        return; // Base case: Extraction completed, stop recursion
    }

    // Safety check: if no one can act, end game
    bool anyoneCanAct = false;
    for (int i = 0; i < humanCount; i++) {
        if (humans[i].canAct()) {
            anyoneCanAct = true;
            break;
        }
    }
    if (!anyoneCanAct) {
        for (int i = 0; i < alienCount; i++) {
            if (aliens[i].canAct()) {
                anyoneCanAct = true;
                break;
            }
        }
    }
    if (!anyoneCanAct) {
        std::cout << "\n*** GAME OVER: No one can act! ***\n";
        return; // Base case: No one can act, stop recursion
    }

    // RECURSIVE CALL: Continue to next round if base cases not met
    playRound(); // Recursively call playRound() for next round
}

bool GameEngine::extractionConditionsMet() const {
    // Check if extraction conditions are met (before extraction itself)
    // 1. Boss Alien defeated
    bool bossDefeated = false;
    for (int i = 0; i < alienCount; i++) {
        if (aliens[i].getType() == "Boss" && !aliens[i].isAlive()) {
            bossDefeated = true;
            break;
        }
    }

    // 2. 3 artifacts collected
    bool artifactsComplete = (artifactsCollected >= 3);

    // 3. At least one human alive
    bool humanAlive = false;
    for (int i = 0; i < humanCount; i++) {
        if (humans[i].isAlive() && !humans[i].isPermanentlyDead()) {
            humanAlive = true;
            break;
        }
    }

    return bossDefeated && artifactsComplete && humanAlive;
}

bool GameEngine::canExtract() const {
    return extractionAvailable && currentRound >= 6 && extractionConditionsMet();
}

bool GameEngine::checkWin() {
    // All win conditions must be true:
    // 1. Boss Alien defeated
    // 2. 3 artifacts collected
    // 3. At least one human alive
    // 4. Extraction completed
    return extractionConditionsMet() && extractionCompleted;
}

bool GameEngine::checkLose() {
    // Check if all humans are permanently dead
    bool allDead = true;
    for (int i = 0; i < humanCount; i++) {
        if (!humans[i].isPermanentlyDead()) {
            allDead = false;
            break;
        }
    }

    return allDead;
}

void GameEngine::attemptExtraction() {
    if (!canExtract()) {
        std::cout << "Extraction not available yet! (Need round 6+ and all win conditions)\n";
        std::cout << "Requirements: Round >= 6, Boss defeated, 3 artifacts, humans alive\n";
        return;
    }

    extractionCompleted = true;
    std::cout << "\n*** EXTRACTION INITIATED! ***\n";
    std::cout << "Extracting entire team...\n";
    
    // Extract all alive humans
    for (int i = 0; i < humanCount; i++) {
        if (humans[i].isAlive() && !humans[i].isPermanentlyDead()) {
            std::cout << humans[i].getName() << " extracted!\n";
        }
    }
    
    std::cout << "\n*** EXTRACTION SUCCESSFUL! All humans extracted! ***\n";
    std::cout << "All objectives completed! Mission accomplished!\n";
    // Game will end on next win check
}

void GameEngine::playGame() {
    std::cout << "=== HUMANS VS ALIENS ===\n";
    std::cout << "Loading game data...\n";
    loadFiles();

    std::cout << "Humans: " << humanCount << ", Aliens: " << alienCount << "\n";
    std::cout << "Weapons: " << weaponCount << ", Powers: " << powerCount << "\n";
    std::cout << "Environments: " << environmentCount << "\n\n";

    // Start recursive game loop
    playRound();
}

