#include <iostream>
#include <vector>
#include <thread>
#include <mutex>
#include <chrono>
#include <cstdlib>
#include <algorithm>

std::vector<std::mutex> forks;
std::vector<int> eat_count;
int num_phlilosopher;

void philosopher(int id, int iterations) {
    int left  = id;
    int right = (id + 1) % num_phlilosopher;

    int first  = std::min(left, right);
    int second = std::max(left, right);

    for (int it = 0; it < iterations; ++it) {
        std::this_thread::sleep_for(std::chrono::milliseconds(10));

        forks[first].lock();
        forks[second].lock();

        std::cout << "Philosopher " << id << " is eating (" << it << ")\n";
        eat_count[id]++;

        std::this_thread::sleep_for(std::chrono::milliseconds(10));

        forks[second].unlock();
        forks[first].unlock();
    }
}

int main(int argc, char** argv) {
    num_phlilosopher = (argc >= 2) ? std::atoi(argv[1]) : 5;
    int iterations = (argc >= 3) ? std::atoi(argv[2]) : 1;


    forks = std::vector<std::mutex>(num_phlilosopher);
    eat_count = std::vector<int>(num_phlilosopher, 0);

    std::vector<std::thread> threads;
    for (int i = 0; i < num_phlilosopher; ++i) {
        threads.emplace_back(philosopher, i, iterations);
    }
    for (auto& t : threads) {
        t.join();
    }

    for (int i = 0; i < num_phlilosopher; ++i) {
        std::cout << "Philosopher " << i << ": " << eat_count[i] << "\n";
    }
    return 0;
}