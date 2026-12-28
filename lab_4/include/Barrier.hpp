#pragma once
#include <barrier>
#include <thread>
#include <vector>
#include <chrono>

void worker_barrier(int chars_per_thread, std::barrier<>* bar) {
    int local = 0;
    for (int i = 0; i < chars_per_thread; ++i) {
        local++;
    }
    bar->arrive_and_wait();
}

long long run_barrier(int num_threads, int chars_per_thread) {
    std::barrier<> bar(num_threads);
    auto start = std::chrono::high_resolution_clock::now();

    std::vector<std::thread> threads;
    for (int i = 0; i < num_threads; ++i) {
        threads.emplace_back(worker_barrier, chars_per_thread, &bar);
    }
    for (auto& t : threads) t.join();

    auto end = std::chrono::high_resolution_clock::now();
    return std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();
}