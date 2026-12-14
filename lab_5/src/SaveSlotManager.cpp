#include "SaveSlotManager.h"

#include <iostream>

void SaveSlotManager::save(const std::string& name, const PlayerMemento& memento) {
    slots.insert_or_assign(name, memento);
}

const PlayerMemento& SaveSlotManager::get(const std::string& name) const {
    return slots.at(name);
}

bool SaveSlotManager::has(const std::string& name) const {
    return slots.find(name) != slots.end();
}

void SaveSlotManager::listSlots() const {
    std::cout << "Save slots ";
    for (const auto& [name, _] : slots) std::cout << name << " ";
}