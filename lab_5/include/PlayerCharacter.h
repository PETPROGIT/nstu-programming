#pragma once
#include <string>
#include <vector>
#include <memory>
#include "Item.h"
#include "PlayerMemento.h"

class PlayerCharacter {
private:
    std::string name;
    int level;
    int currentHp;
    int maxHp;
    int gold;
    std::vector<std::shared_ptr<Item>> inventory;
    std::string location;

public:
    PlayerCharacter(const std::string& name);

    void takeDamage(int hp);
    void heal(int hp);
    void addGold(int amount);
    void spendGold(int amount);
    
    void addItem(std::shared_ptr<Item> item); 
    void useItem(size_t index);
    void moveTo(const std::string& loc);

    PlayerMemento saveState() const;
    void restoreState(const PlayerMemento& memento);

    void printState() const;
};