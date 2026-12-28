#pragma once
#include "Lock.hpp"
#include <atomic>
#include <thread>

class SpinWait : public Lock {
    std::atomic_flag flag = ATOMIC_FLAG_INIT;
public:
    void lock() override {
        while (flag.test_and_set(std::memory_order_acquire)) {
            std::this_thread::yield();
        }
    }
    void unlock() override {
        flag.clear(std::memory_order_release);
    }
};
