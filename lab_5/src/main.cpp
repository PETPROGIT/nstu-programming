#include <iostream>

#include "PlayerCharacter.h"
#include "SaveSlotManager.h"


int main() {
    SaveSlotManager save_slots;
    PlayerCharacter hero("Warrior");
    hero.printState();
    save_slots.save("AutoSave", hero.saveState());

    hero.addGold(50);
    hero.spendGold(15);
    hero.addItem(std::make_shared<Weapon>());
    hero.spendGold(25);
    hero.moveTo("Forest");
    hero.takeDamage(50);
    hero.useItem(0);
    hero.printState();
    save_slots.save("QuickSave", hero.saveState());

    hero.useItem(1);

    if (save_slots.has("AutoSave")) {
        hero.restoreState(save_slots.get("AutoSave"));
    }
    hero.printState();

    return 0;
}