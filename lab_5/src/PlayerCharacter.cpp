#include "PlayerCharacter.h"
#include <algorithm>
#include <iostream>
#include <stdexcept>

PlayerCharacter::PlayerCharacter(const std::string& name)
    : name(name), level(1), currentHp(100), maxHp(100),
      gold(50), location("Village") {
    inventory.push_back(std::make_shared<Potion>());
    inventory.push_back(std::make_shared<Potion>());
}

void PlayerCharacter::takeDamage(int hp) {
    currentHp = std::max(0, currentHp - hp);
}

void PlayerCharacter::heal(int hp) {
    currentHp = std::min(maxHp, currentHp + hp);
}

void PlayerCharacter::addGold(int amount) {
    gold += amount;
}

void PlayerCharacter::spendGold(int amount) {
    if (amount > gold) throw std::runtime_error("Not enough gold");
    gold -= amount;
}

void PlayerCharacter::addItem(std::shared_ptr<Item> item) {
    inventory.push_back(item);
}

void PlayerCharacter::useItem(size_t index) {
    if (index < inventory.size()) {
        inventory[index]->use(*this); 
        inventory.erase(inventory.begin() + index);
    } else {
        std::cout << "Error\n";
    }
}

void PlayerCharacter::moveTo(const std::string& loc) {
    location = loc;
}

PlayerMemento PlayerCharacter::saveState() const {
    return PlayerMemento(level, currentHp, maxHp, gold, inventory, location);
}

void PlayerCharacter::restoreState(const PlayerMemento& m) {
    level = m.level;
    currentHp = m.currentHp;
    maxHp = m.maxHp;
    gold = m.gold;
    inventory = m.inventory;
    location = m.location;
}

void PlayerCharacter::printState() const {
    std::cout << "___________\n";
    std::cout << "Name: " << name << "\n"
              << "Level: " << level << "\n"
              << "HP: " << currentHp << "/" << maxHp << "\n"
              << "Gold: " << gold << "\n"
              << "Location: " << location << "\n"
              << "Inventory: ";
    for (const auto& item : inventory) {
        std::cout << "[" << item->getName() << "] "; 
    }
    std::cout << "\n___________";
    std::cout << "\n";
}