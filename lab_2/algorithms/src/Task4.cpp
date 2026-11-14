#include "Task4.h"
#include "Array.h"
#include <iostream>
#include <string>

namespace Algorithms {

void runTask4() {
    std::string s, p;
    std::cout << "Текст и шаблон: ";
    if (!(std::cin >> s >> p)) return;

    Array::Array dp;
    Array::Create(dp, p.length() + 1);
    
    Array::PushBack(dp, "1");
    
    for (size_t j = 1; j <= p.length(); ++j) {
        if (p[j - 1] == '*') {
            Array::PushBack(dp, Array::Get(dp, j - 1));
        } else {
            Array::PushBack(dp, "0");
        }
    }

    for (size_t i = 1; i <= s.length(); ++i) {
        Array::Array next_dp;
        Array::Create(next_dp, p.length() + 1);
        Array::PushBack(next_dp, "0");

        for (size_t j = 1; j <= p.length(); ++j) {
            if (p[j - 1] == '*') {
                if (Array::Get(dp, j) == "1" || Array::Get(next_dp, j - 1) == "1") {
                    Array::PushBack(next_dp, "1");
                } else {
                    Array::PushBack(next_dp, "0");
                }
            } else if (p[j - 1] == '?' || p[j - 1] == s[i - 1]) {
                Array::PushBack(next_dp, Array::Get(dp, j - 1));
            } else {
                Array::PushBack(next_dp, "0");
            }
        }

        Array::Clear(dp);
        dp = next_dp;
    }

    if (Array::Get(dp, p.length()) == "1") {
        std::cout << "Соответствует\n";
    } else {
        std::cout << "Не соответствует\n";
    }

    Array::Clear(dp);
}

}