#pragma once
#include "Lock.hpp"
#include <mutex>
#include <condition_variable>

class Monitor : public Lock {
    std::mutex m;
    std::condition_variable cv;
    bool busy = false;
public:
    void lock() override {
        std::unique_lock<std::mutex> lk(m);
        cv.wait(lk, [this] { return !busy; });
        busy = true;
    }
    void unlock() override {
        std::lock_guard<std::mutex> lk(m);
        busy = false;
        cv.notify_one();
    }
};
