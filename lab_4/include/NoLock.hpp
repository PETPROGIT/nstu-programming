#pragma once
#include "Lock.hpp"

class NoLock : public Lock {
public:
    void lock() override {}
    void unlock() override {}
};
