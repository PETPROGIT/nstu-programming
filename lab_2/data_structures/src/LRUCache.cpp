#include "LRUCache.h"
#include <string>
#include <cstdint>

namespace LRU {

void moveToFront(Cache& c, LinkedList::Node* node) {
    if (node == c.list.head) return;

    if (node->prev) node->prev->next = node->next;
    if (node->next) node->next->prev = node->prev;
    else c.list.tail = node->prev;

    node->prev = nullptr;
    node->next = c.list.head;
    if (c.list.head) c.list.head->prev = node;
    c.list.head = node;
}

void Create(Cache& c, size_t capacity) {
    c.capacity = capacity;
    c.size = 0;
    HashTable::Create(c.map, capacity * 2, HashTable::Method::LINEAR);
}

void Set(Cache& c, int key, int value) {
    std::string ptrStr;
    std::string sKey = std::to_string(key);
    
    if (HashTable::Find(c.map, sKey, ptrStr)) {
        LinkedList::Node* node = (LinkedList::Node*)std::stoull(ptrStr);
        node->value = sKey + ":" + std::to_string(value);
        moveToFront(c, node);
    } else {
        if (c.size == c.capacity && c.capacity > 0) {
            LinkedList::Node* tail = c.list.tail;
            size_t colonPos = tail->value.find(':');
            std::string oldKeyStr = tail->value.substr(0, colonPos);
            
            HashTable::Remove(c.map, oldKeyStr);
            LinkedList::PopBack(c.list);
            c.size--;
        }
        
        if (c.capacity > 0) {
            LinkedList::PushFront(c.list, sKey + ":" + std::to_string(value));
            LinkedList::Node* newNode = c.list.head;
            HashTable::Insert(c.map, sKey, std::to_string((uintptr_t)newNode));
            c.size++;
        }
    }
}

int Get(Cache& c, int key) {
    std::string ptrStr;
    std::string sKey = std::to_string(key);
    
    if (HashTable::Find(c.map, sKey, ptrStr)) {
        LinkedList::Node* node = (LinkedList::Node*)std::stoull(ptrStr);
        moveToFront(c, node);
        
        size_t colonPos = node->value.find(':');
        return std::stoi(node->value.substr(colonPos + 1));
    }
    
    return -1;
}

void Clear(Cache& c) {
    HashTable::Clear(c.map);
    LinkedList::Clear(c.list);
    c.size = 0;
}

}