#include "Item.h"
#include "PlayerCharacter.h"
#include <iostream>

void Potion::use(PlayerCharacter& hero) {
    hero.heal(healAmount); 
    std::cout << "Used a potion\n";
}

void Weapon::use(PlayerCharacter& hero) {
    std::cout << "shot --> -->\n";
}