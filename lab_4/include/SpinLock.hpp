#pragma once
#include "Lock.hpp"
#include <atomic>

class SpinLock : public Lock {
    std::atomic_flag flag = ATOMIC_FLAG_INIT;
public:
    void lock() override {
        while (flag.test_and_set(std::memory_order_acquire)) {}
    }
    void unlock() override {
        flag.clear(std::memory_order_release);
    }
};
