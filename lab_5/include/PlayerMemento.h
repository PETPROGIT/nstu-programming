#pragma once
#include <string>
#include <memory>
#include <vector>
#include "Item.h"

class PlayerCharacter;

class PlayerMemento {
private:
    friend class PlayerCharacter;

    int level;
    int currentHp;
    int maxHp;
    int gold;
    std::vector<std::shared_ptr<Item>> inventory;
    std::string location;

    PlayerMemento(int level, int currentHp, int maxHp, int gold, std::vector<std::shared_ptr<Item>> inventory, std::string location)
        : level(level), currentHp(currentHp), maxHp(maxHp), gold(gold),
          inventory(std::move(inventory)), location(std::move(location)) {}
};