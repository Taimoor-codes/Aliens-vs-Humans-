// Weapon.h
// Student: [Your Name]
// Date: [Current Date]
// Description: Weapon data class

#ifndef WEAPON_H
#define WEAPON_H

#include <string>

class Weapon {
public:
    int id;
    std::string name;
    std::string type;
    int baseDamage;
    int ammo;
    int maxAmmo;
    int range;
    std::string specialEffect;

    Weapon();
    Weapon(int id, const std::string& name, const std::string& type, 
           int baseDamage, int ammo, int range, const std::string& specialEffect);
};

#endif // WEAPON_H

