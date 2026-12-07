#pragma once
#include <string>
#include <iostream>
class HashTable {
public:
    enum class Method { LINEAR, DOUBLE };
private:
    struct Entry {
        std::string key;
        std::string value;
        bool isOccupied;
        bool isDeleted;
        Entry() : isOccupied(false), isDeleted(false) {}
    };
    Entry* data;
    size_t size;
    size_t capacity;
    Method method;
    int FoldingHash(const std::string& key) const;
    void Resize();
public:
    explicit HashTable(size_t capacity = 16, Method method = Method::LINEAR);
    HashTable(const HashTable& other);
    HashTable& operator=(HashTable other);
    ~HashTable();
    void Swap(HashTable& other);
    void Insert(const std::string& key, const std::string& value);
    bool Find(const std::string& key, std::string& outValue) const;
    std::string Remove(const std::string& key);
    void SaveBin(std::ostream& out) const;
    void LoadBin(std::istream& in);
    void SaveText(std::ostream& out) const;
    void LoadText(std::istream& in);
};