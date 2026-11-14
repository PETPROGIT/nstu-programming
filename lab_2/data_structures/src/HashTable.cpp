#include "HashTable.h"

namespace HashTable {

int FoldingHash(const std::string& key) {
    int sumAscii = 0;
    for (unsigned char c : key) {
        sumAscii += c;
    }

    int sum = 0;
    int k = sumAscii;
    while (k > 0) {
        sum += k % 1000;
        k /= 1000;
    }
    return sum;
}

void Create(HashTable& ht, size_t capacity, Method method) {
    ht.capacity = capacity;
    ht.data = new Entry[capacity];
    ht.size = 0;
    ht.method = method;
    ht.collisions = 0;
}

void Resize(HashTable& ht) {
    size_t oldCap = ht.capacity;
    Entry* oldData = ht.data;
    ht.capacity *= 2;
    ht.data = new Entry[ht.capacity];
    ht.size = 0;
    for (size_t i = 0; i < oldCap; ++i) {
        if (oldData[i].isOccupied && !oldData[i].isDeleted) {
            Insert(ht, oldData[i].key, oldData[i].value);
        }
    }
    delete[] oldData;
}

void Insert(HashTable& ht, const std::string& key, const std::string& value) {
    if (ht.size * 10 >= ht.capacity * 7) {
        Resize(ht);
    }
    
    int baseHash = FoldingHash(key);
    int index = baseHash % ht.capacity;
    int step = 1;
    
    if (ht.method == Method::DOUBLE) {
        step = 7 - (baseHash % 7);
        if (step == 0) step = 1;
    }
    
    int firstDeleted = -1;
    for (size_t i = 0; i < ht.capacity; ++i) {
        if (!ht.data[index].isOccupied) {
            if (firstDeleted != -1) index = firstDeleted;
            ht.data[index].key = key;
            ht.data[index].value = value;
            ht.data[index].isOccupied = true;
            ht.data[index].isDeleted = false;
            ht.size++;
            return;
        } else if (ht.data[index].isOccupied && ht.data[index].isDeleted) {
            if (firstDeleted == -1) firstDeleted = index;
        } else if (ht.data[index].isOccupied && ht.data[index].key == key) {
            ht.data[index].value = value;
            return;
        }
        
        ht.collisions++;
        index = (index + step) % ht.capacity;
    }
}

bool Find(const HashTable& ht, const std::string& key, std::string& outValue) {
    int baseHash = FoldingHash(key);
    int index = baseHash % ht.capacity;
    int step = 1;
    
    if (ht.method == Method::DOUBLE) {
        step = 7 - (baseHash % 7);
        if (step == 0) step = 1;
    }
    
    for (size_t i = 0; i < ht.capacity; ++i) {
        if (!ht.data[index].isOccupied) {
            return false;
        }
        if (ht.data[index].isOccupied && !ht.data[index].isDeleted && ht.data[index].key == key) {
            outValue = ht.data[index].value;
            return true;
        }
        index = (index + step) % ht.capacity;
    }
    return false;
}

std::string Remove(HashTable& ht, const std::string& key) {
    int baseHash = FoldingHash(key);
    int index = baseHash % ht.capacity;
    int step = 1;
    
    if (ht.method == Method::DOUBLE) {
        step = 7 - (baseHash % 7);
        if (step == 0) step = 1;
    }
    
    for (size_t i = 0; i < ht.capacity; ++i) {
        if (!ht.data[index].isOccupied) {
            return "";
        }
        if (ht.data[index].isOccupied && !ht.data[index].isDeleted && ht.data[index].key == key) {
            ht.data[index].isDeleted = true;
            ht.size--;
            return ht.data[index].value;
        }
        index = (index + step) % ht.capacity;
    }
    return "";
}

void Clear(HashTable& ht) {
    delete[] ht.data;
    ht.data = nullptr;
    ht.capacity = 0;
    ht.size = 0;
    ht.collisions = 0;
}

}