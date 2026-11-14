#include "HashTable.h"
#include <iostream>
#include <chrono>
#include <string>

void runBench(HashTable::Method method, int n) {
    HashTable::HashTable ht;
    HashTable::Create(ht, 16, method);

    std::string methodName = (method == HashTable::Method::LINEAR) ? "LINEAR" : "DOUBLE";
    std::cout << "Метод: " << methodName << '\n';
    std::cout << "Элементов: " << n << '\n';

    auto startIns = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < n; ++i) {
        HashTable::Insert(ht, "key" + std::to_string(i), "val");
    }
    auto endIns = std::chrono::high_resolution_clock::now();
    auto timeInsert = std::chrono::duration_cast<std::chrono::microseconds>(endIns - startIns).count();

    size_t insCollisions = ht.collisions;

    std::string s;
    auto startFind = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < n; ++i) {
        HashTable::Find(ht, "key" + std::to_string(i), s);
    }
    auto endFind = std::chrono::high_resolution_clock::now();
    auto timeFind = std::chrono::duration_cast<std::chrono::microseconds>(endFind - startFind).count();
    
    auto startRem = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < n; ++i) {
        HashTable::Remove(ht, "key" + std::to_string(i));
    }
    auto endRem = std::chrono::high_resolution_clock::now();
    auto timeRemove = std::chrono::duration_cast<std::chrono::microseconds>(endRem - startRem).count();

    std::cout << "Коллизии: " << insCollisions << '\n';
    std::cout << "Вставка: " << timeInsert << '\n';
    std::cout << "Поиск: " << timeFind << " мкс\n";
    std::cout << "Удаление: " << timeRemove << " мкс\n\n";

    HashTable::Clear(ht);
}

int main() {
    int n = 10000;

    runBench(HashTable::Method::LINEAR, n);
    runBench(HashTable::Method::DOUBLE, n);

    return 0;
}