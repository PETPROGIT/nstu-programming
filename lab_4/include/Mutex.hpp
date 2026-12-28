#pragma once
#include "Lock.hpp"
#include <mutex>

class Mutex : public Lock {
    std::mutex m;
public:
    void lock() override { m.lock(); }
    void unlock() override { m.unlock(); }
};
