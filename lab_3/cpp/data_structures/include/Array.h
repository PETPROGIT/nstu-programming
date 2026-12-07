#pragma once
#include <cstddef>
#include <string>
#include <iostream>
class Array {
private:
    std::string* data;
    size_t size;
    size_t capacity;
    void resize(size_t new_capacity);
public:
    Array();
    Array(const Array& other);
    Array& operator=(Array other);
    ~Array();
    void Swap(Array& other);
    void PushBack(const std::string& value);
    void Insert(size_t index, const std::string& value);
    const std::string& Get(size_t index) const;
    void Set(size_t index, const std::string& value);
    std::string RemoveAt(size_t index);
    size_t Length() const;
    void Read() const;
    void SaveBin(std::ostream& out) const;
    void LoadBin(std::istream& in);
    void SaveText(std::ostream& out) const;
    void LoadText(std::istream& in);
};