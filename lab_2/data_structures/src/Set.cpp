#include "Set.h"
#include <string>

namespace MySet {

void Create(Set& s, size_t capacity, HashTable::Method method) {
    HashTable::Create(s.ht, capacity, method);
}

void Add(Set& s, int key) {
    HashTable::Insert(s.ht, std::to_string(key), "");
}

int Del(Set& s, int key) {
    HashTable::Remove(s.ht, std::to_string(key));
    return key;
}

bool At(const Set& s, int key) {
    std::string dummy;
    return HashTable::Find(s.ht, std::to_string(key), dummy);
}

void Clear(Set& s) {
    HashTable::Clear(s.ht);
}

void Union(Set& result, const Set& a, const Set& b) {
    for (size_t i = 0; i < a.ht.capacity; ++i) {
        if (a.ht.data[i].isOccupied && !a.ht.data[i].isDeleted) {
            Add(result, std::stoi(a.ht.data[i].key));
        }
    }
    for (size_t i = 0; i < b.ht.capacity; ++i) {
        if (b.ht.data[i].isOccupied && !b.ht.data[i].isDeleted) {
            Add(result, std::stoi(b.ht.data[i].key));
        }
    }
}

void Intersection(Set& result, const Set& a, const Set& b) {
    for (size_t i = 0; i < a.ht.capacity; ++i) {
        if (a.ht.data[i].isOccupied && !a.ht.data[i].isDeleted) {
            int key = std::stoi(a.ht.data[i].key);
            if (At(b, key)) {
                Add(result, key);
            }
        }
    }
}

void Difference(Set& result, const Set& a, const Set& b) {
    for (size_t i = 0; i < a.ht.capacity; ++i) {
        if (a.ht.data[i].isOccupied && !a.ht.data[i].isDeleted) {
            int key = std::stoi(a.ht.data[i].key);
            if (!At(b, key)) {
                Add(result, key);
            }
        }
    }
}

}