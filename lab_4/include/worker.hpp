#pragma once
#include "Lock.hpp"

int total_chars = 0;

inline void worker(int chars_per_thread, Lock* lock) {
    for (int i = 0; i < chars_per_thread; ++i) {
        lock->lock();
        total_chars++;
        lock->unlock();
    }
}
