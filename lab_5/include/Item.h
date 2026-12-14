#pragma once
#include <string>

class PlayerCharacter;

class Item {
public:
    virtual ~Item() = default;
    virtual std::string getName() const = 0;
    virtual void use(PlayerCharacter& hero) = 0; 
};

class Potion : public Item {
    int healAmount = 20;
public:
    std::string getName() const override { return "Potion"; }
    void use(PlayerCharacter& hero) override;
};

class Weapon : public Item {
public:
    std::string getName() const override { return "Weapon"; }
    void use(PlayerCharacter& hero) override;
};