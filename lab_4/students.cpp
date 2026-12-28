#include <iostream>
#include <vector>
#include <string>
#include <thread>
#include <random>
#include <chrono>
#include <cstdlib>

struct SessionResult {
    int semester;
    std::string discipline;
    int grade;
};

struct Student {
    std::string name;
    std::string group;
    std::vector<SessionResult> results;
};

std::vector<Student> students;

void generate(int n) {
    std::mt19937 rng(42);
    const std::string groups[] = {"а", "б", "в", "г", "д"};
    std::uniform_int_distribution<int> group_dist(0, 4);
    std::uniform_int_distribution<int> sem_dist(1, 8);
    std::uniform_int_distribution<int> grade_dist(2, 5);
    std::uniform_int_distribution<int> disc_count(3, 5);

    for (int i = 0; i < n; ++i) {
        Student s;
        s.name = "Student_" + std::to_string(i);
        s.group = groups[group_dist(rng)];
        int cnt = disc_count(rng);
        for (int j = 0; j < cnt; ++j) {
            SessionResult r;
            r.semester = sem_dist(rng);
            r.discipline = "Disc_" + std::to_string(j);
            r.grade = grade_dist(rng);
            s.results.push_back(r);
        }
        students.push_back(s);
    }
}

bool matches(const Student& s, const std::string& group, int semester) {
    if (s.group != group) return false;
    bool has = false;
    for (const auto& r : s.results) {
        if (r.semester == semester) {
            has = true;
            if (r.grade < 4) return false;
        }
    }
    return has;
}

std::vector<std::string> find_seq(const std::string& group, int semester) {
    std::vector<std::string> res;
    for (const auto& s : students) {
        if (matches(s, group, semester)) {
            res.push_back(s.name);
        }
    }
    return res;
}

std::vector<std::string> find_par(const std::string& group, int semester, int num_threads) {
    int n = static_cast<int>(students.size());
    std::vector<std::vector<std::string>> local(num_threads);
    std::vector<std::thread> threads;

    for (int t = 0; t < num_threads; ++t) {
        threads.emplace_back([&, t]() {
            int begin = static_cast<int>((long long)n * t / num_threads);
            int end = static_cast<int>((long long)n * (t + 1) / num_threads);
            for (int i = begin; i < end; ++i) {
                if (matches(students[i], group, semester)) {
                    local[t].push_back(students[i].name);
                }
            }
        });
    }
    for (auto& th : threads) th.join();

    std::vector<std::string> res;
    for (auto& v : local) res.insert(res.end(), v.begin(), v.end());
    return res;
}

int main(int argc, char** argv) {
    int n = (argc >= 2) ? std::atoi(argv[1]) : 100000;
    std::string group = (argc >= 3) ? argv[2] : "г";
    int semester = (argc >= 4) ? std::atoi(argv[3]) : 3;
    int num_threads = (argc >= 5) ? std::atoi(argv[4]) : 4;

    generate(n);

    auto t0 = std::chrono::high_resolution_clock::now();
    auto seq = find_seq(group, semester);
    auto t1 = std::chrono::high_resolution_clock::now();

    auto par = find_par(group, semester, num_threads);
    auto t2 = std::chrono::high_resolution_clock::now();

    auto seq_us = std::chrono::duration_cast<std::chrono::microseconds>(t1 - t0).count();
    auto par_us = std::chrono::duration_cast<std::chrono::microseconds>(t2 - t1).count();

    std::cout << "Sequential list == Parallel list: " << ((par == seq) ? "True\n\n" : "False\n\n");
    std::cout << "Sequential\n";
    // for (const auto& name : seq) std::cout << name << "\n";
    std::cout << "Count: " << seq.size() << "\n\n";

    std::cout << "Parallel, " << num_threads << " threads\n";
    // for (const auto& name : par) std::cout << name << "\n";
    std::cout << "Count: " << par.size() << "\n\n";

    std::cout << "Sequential time: " << seq_us << " us\n";
    std::cout << "Parallel time:   " << par_us << " us\n";
}