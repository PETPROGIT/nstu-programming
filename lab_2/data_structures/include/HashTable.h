#pragma once
#include <string>

namespace HashTable {

enum class Method {
    LINEAR,
    DOUBLE
};

struct Entry {
    std::string key;
    std::string value;
    bool isOccupied = false;
    bool isDeleted = false;
};

struct HashTable {
    Entry* data = nullptr;
    size_t size = 0;
    size_t capacity = 0;
    Method method;
    size_t collisions = 0; 
};

int FoldingHash(const std::string& key);
void Create(HashTable& ht, size_t capacity, Method method);
void Insert(HashTable& ht, const std::string& key, const std::string& value);
bool Find(const HashTable& ht, const std::string& key, std::string& outValue);
std::string Remove(HashTable& ht, const std::string& key);
void Clear(HashTable& ht);

}