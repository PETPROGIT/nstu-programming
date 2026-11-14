#include "Task1.h"
#include "Stack.h"
#include <iostream>
#include <map>
#include <vector>
#include <string>

namespace Algorithms {

bool dfs(const std::string& node, 
         std::map<std::string, std::vector<std::string>>& graph,
         std::map<std::string, int>& colors,
         Stack::Stack& resultStack) {
    
    colors[node] = 1;

    for (const std::string& neighbor : graph[node]) {
        if (colors[neighbor] == 1) {
            return false;
        }
        if (colors[neighbor] == 0) {
            if (!dfs(neighbor, graph, colors, resultStack)) {
                return false;
            }
        }
    }

    colors[node] = 2;
    Stack::Push(resultStack, node);
    return true;
}

void runTask1() {
    int n, m;
    std::cout << "Количество задач и количество зависимостей: ";
    if (!(std::cin >> n >> m)) return;

    std::map<std::string, std::vector<std::string>> graph;
    std::map<std::string, int> colors;
    
    std::cout << "Задачи: ";
    for (int i = 0; i < n; ++i) {
        std::string task;
        std::cin >> task;
        colors[task] = 0;
    }

    std::cout << "Зависимости: \n";
    for (int i = 0; i < m; ++i) {
        std::string a, b;
        std::cin >> a >> b;
        graph[b].push_back(a); 
    }

    Stack::Stack st;
    bool possible = true;

    for (const auto& pair : colors) {
        if (colors[pair.first] == 0) {
            if (!dfs(pair.first, graph, colors, st)) {
                possible = false;
                break;
            }
        }
    }

    if (possible) {
        std::cout << "Возможно\n";
        std::cout << "Порядок: ";
        Stack::Read(st);
    } else {
        std::cout << "Невозможно\n";
    }

    Stack::Clear(st);
}

}