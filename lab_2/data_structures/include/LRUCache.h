#pragma once
#include "LinkedList.h"
#include "HashTable.h"

namespace LRU {

struct Cache {
    LinkedList::LinkedList list;
    HashTable::HashTable map;
    size_t capacity;
    size_t size;
};

void Create(Cache& c, size_t capacity);
void Set(Cache& c, int key, int value);
int Get(Cache& c, int key);
void Clear(Cache& c);

}