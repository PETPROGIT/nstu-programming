#pragma once
#include <map>
#include <string>

#include "PlayerMemento.h"

class SaveSlotManager {
private:
    std::map<std::string, PlayerMemento> slots;

public:
    void save(const std::string& name, const PlayerMemento& memento);
    const PlayerMemento& get(const std::string& name) const;
    bool has(const std::string& name) const;
    void listSlots() const;
};