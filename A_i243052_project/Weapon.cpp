// Weapon.cpp
// Student: [Your Name]
// Date: [Current Date]
// Description: Implementation of Weapon class

#include "Weapon.h"

Weapon::Weapon() 
    : id(0), name(""), type(""), baseDamage(0), ammo(0), maxAmmo(0), range(0), specialEffect("") {}

Weapon::Weapon(int id, const std::string& name, const std::string& type,
               int baseDamage, int ammo, int range, const std::string& specialEffect)
    : id(id), name(name), type(type), baseDamage(baseDamage), 
      ammo(ammo), maxAmmo(ammo), range(range), specialEffect(specialEffect) {}

