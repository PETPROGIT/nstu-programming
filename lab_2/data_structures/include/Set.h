#pragma once
#include "HashTable.h"

namespace MySet {

struct Set {
    HashTable::HashTable ht;
};

void Create(Set& s, size_t capacity, HashTable::Method method);
void Add(Set& s, int key);
int Del(Set& s, int key);
bool At(const Set& s, int key);
void Clear(Set& s);

void Union(Set& result, const Set& a, const Set& b);
void Intersection(Set& result, const Set& a, const Set& b);
void Difference(Set& result, const Set& a, const Set& b);

}