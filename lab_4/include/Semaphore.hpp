#pragma once
#include "Lock.hpp"
#include <semaphore>

class Semaphore : public Lock {
    std::binary_semaphore sem{1};
public:
    void lock() override { sem.acquire(); }
    void unlock() override { sem.release(); }
};
