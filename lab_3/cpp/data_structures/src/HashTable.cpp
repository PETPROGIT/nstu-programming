#include "HashTable.h"
#include <numeric>
#include <utility>

int HashTable::FoldingHash(const std::string& key) const {
    int sumAscii = std::accumulate(key.begin(), key.end(), 0);
    int sum = 0, k = sumAscii;
    while (k > 0) { sum += k % 1000; k /= 1000; }
    return sum;
}
HashTable::HashTable(size_t cap, Method m) : size(0), capacity(cap), method(m) {
    if (capacity == 0) capacity = 16;
    data = new Entry[capacity];
}
HashTable::HashTable(const HashTable& other) : size(0), capacity(other.capacity), method(other.method) {
    data = new Entry[capacity];
    for (size_t i = 0; i < other.capacity; ++i) {
        if (other.data[i].isOccupied && !other.data[i].isDeleted) Insert(other.data[i].key, other.data[i].value);
    }
}
void HashTable::Swap(HashTable& other) {
    std::swap(data, other.data); std::swap(size, other.size); std::swap(capacity, other.capacity); std::swap(method, other.method);
}
HashTable& HashTable::operator=(HashTable other) { Swap(other); return *this; }
HashTable::~HashTable() { delete[] data; }
void HashTable::Resize() {
    size_t oldCap = capacity; Entry* oldData = data; capacity *= 2; data = new Entry[capacity]; size = 0;
    for (size_t i = 0; i < oldCap; ++i) {
        if (oldData[i].isOccupied && !oldData[i].isDeleted) Insert(oldData[i].key, oldData[i].value);
    }
    delete[] oldData;
}
void HashTable::Insert(const std::string& key, const std::string& value) {
    if (size * 10 >= capacity * 7) Resize();
    int baseHash = FoldingHash(key); int index = baseHash % capacity; int step = 1;
    if (method == Method::DOUBLE) step = 7 - (baseHash % 7);
    int firstDeleted = -1;
    for (size_t i = 0; i < capacity; ++i) {
        if (!data[index].isOccupied) {
            if (firstDeleted != -1) index = firstDeleted;
            data[index].key = key; data[index].value = value; data[index].isOccupied = true; data[index].isDeleted = false; size++; return;
        } else if (data[index].isDeleted) {
            if (firstDeleted == -1) firstDeleted = index;
        } else if (data[index].key == key) {
            data[index].value = value; return;
        }
        index = (index + step) % capacity;
    }
}
bool HashTable::Find(const std::string& key, std::string& outValue) const {
    int baseHash = FoldingHash(key); int index = baseHash % capacity; int step = 1;
    if (method == Method::DOUBLE) step = 7 - (baseHash % 7);
    for (size_t i = 0; i < capacity; ++i) {
        if (!data[index].isOccupied) return false;
        if (!data[index].isDeleted && data[index].key == key) {
            outValue = data[index].value; return true;
        }
        index = (index + step) % capacity;
    }
    return false;
}
std::string HashTable::Remove(const std::string& key) {
    int baseHash = FoldingHash(key); int index = baseHash % capacity; int step = 1;
    if (method == Method::DOUBLE) step = 7 - (baseHash % 7);
    for (size_t i = 0; i < capacity; ++i) {
        if (!data[index].isOccupied) return "";
        if (!data[index].isDeleted && data[index].key == key) {
            data[index].isDeleted = true; size--; return data[index].value;
        }
        index = (index + step) % capacity;
    }
    return "";
}
void HashTable::SaveBin(std::ostream& out) const {
    out.write(reinterpret_cast<const char*>(&capacity), sizeof(capacity));
    out.write(reinterpret_cast<const char*>(&size), sizeof(size));
    int methodInt = static_cast<int>(method); out.write(reinterpret_cast<const char*>(&methodInt), sizeof(methodInt));
    for (size_t i = 0; i < capacity; ++i) {
        if (data[i].isOccupied && !data[i].isDeleted) {
            size_t keyLen = data[i].key.size(); out.write(reinterpret_cast<const char*>(&keyLen), sizeof(keyLen)); out.write(data[i].key.data(), keyLen);
            size_t valueLen = data[i].value.size(); out.write(reinterpret_cast<const char*>(&valueLen), sizeof(valueLen)); out.write(data[i].value.data(), valueLen);
        }
    }
}
void HashTable::LoadBin(std::istream& in) {
    size_t newCap, newSize; int methodInt;
    in.read(reinterpret_cast<char*>(&newCap), sizeof(newCap)); in.read(reinterpret_cast<char*>(&newSize), sizeof(newSize)); in.read(reinterpret_cast<char*>(&methodInt), sizeof(methodInt));
    delete[] data; capacity = newCap; size = 0; method = static_cast<Method>(methodInt); data = new Entry[capacity];
    for (size_t i = 0; i < newSize; ++i) {
        size_t keyLen, valueLen;
        in.read(reinterpret_cast<char*>(&keyLen), sizeof(keyLen)); std::string key(keyLen, '\0'); in.read(&key[0], keyLen);
        in.read(reinterpret_cast<char*>(&valueLen), sizeof(valueLen)); std::string value(valueLen, '\0'); in.read(&value[0], valueLen);
        Insert(key, value);
    }
}
void HashTable::SaveText(std::ostream& out) const {
    out << capacity << " " << static_cast<int>(method) << " " << size << " ";
    for (size_t i = 0; i < capacity; ++i) {
        if (data[i].isOccupied && !data[i].isDeleted) out << data[i].key << " " << data[i].value << " ";
    }
}
void HashTable::LoadText(std::istream& in) {
    size_t newCap, newSize; int methodInt;
    in >> newCap >> methodInt >> newSize;
    delete[] data; capacity = newCap; size = 0; method = static_cast<Method>(methodInt); data = new Entry[capacity];
    for (size_t i = 0; i < newSize; ++i) {
        std::string key, value; in >> key >> value; Insert(key, value);
    }
}