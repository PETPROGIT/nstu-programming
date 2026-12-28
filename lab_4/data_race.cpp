#include <iostream>
#include <thread>
#include <vector>
#include <chrono>
#include <cstdlib>

#include "include/NoLock.hpp"
#include "include/Mutex.hpp"
#include "include/SpinLock.hpp"
#include "include/SpinWait.hpp"
#include "include/Semaphore.hpp"
#include "include/Monitor.hpp"
#include "include/worker.hpp"
#include "include/Barrier.hpp"

long long run(int num_threads, int chars_per_thread, Lock* lock) {
    total_chars = 0;
    auto start = std::chrono::high_resolution_clock::now();

    std::vector<std::thread> threads;
    for (int i = 0; i < num_threads; ++i) {
        threads.emplace_back(worker, chars_per_thread, lock);
    }
    for (auto& t : threads) {
        t.join();
    }

    auto end = std::chrono::high_resolution_clock::now();
    return std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();
}

void report(const char* name, int num_threads, int chars_per_thread, long long us) {
    std::cout << name 
              << "\nThreads: " << num_threads
              << "\nExpected: " << num_threads * chars_per_thread
              << "\nGot: " << total_chars
              << "\nTime: " << us << "us\n\n";
}

int main(int argc, char** argv) {
    int num_threads = (argc >= 2) ? std::atoi(argv[1]) : 1;
    int chars_per_thread = 1000000;

    NoLock no_lock;
    Mutex mutex;
    SpinLock spin_lock;
    SpinWait spin_wait;
    Semaphore semaphore;
    Monitor monitor;

    report("Without lock", num_threads, chars_per_thread, run(num_threads, chars_per_thread, &no_lock));
    report("Mutex", num_threads, chars_per_thread, run(num_threads, chars_per_thread, &mutex));
    report("SpinLock", num_threads, chars_per_thread, run(num_threads, chars_per_thread, &spin_lock));
    report("SpinWait", num_threads, chars_per_thread, run(num_threads, chars_per_thread, &spin_wait));
    report("Semaphore", num_threads, chars_per_thread, run(num_threads, chars_per_thread, &semaphore));
    report("Monitor", num_threads, chars_per_thread, run(num_threads, chars_per_thread, &monitor));
    std::cout << "Barrier\nThreads: " << num_threads
          << "\nTime: " << run_barrier(num_threads, chars_per_thread) << "us\n";
    return 0;
}
