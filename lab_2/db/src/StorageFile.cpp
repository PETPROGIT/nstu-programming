#include "StorageFile.h"
#include <fstream>
#include <sstream>
#include <vector>
#include <string>

namespace Db {

void SaveToFile(const std::string& path, Storage& st) {
    std::ofstream f(path);
    
    for (auto& p : st.sets) {
        f << "SET " << p.first;
        for (size_t i = 0; i < p.second.ht.capacity; ++i) {
            if (p.second.ht.data[i].isOccupied && !p.second.ht.data[i].isDeleted) {
                f << " " << p.second.ht.data[i].key;
            }
        }
        f << "\n";
    }

    for (auto& p : st.hashes) {
        f << "HASH " << p.first << " " << (p.second.method == HashTable::Method::LINEAR ? "LIN" : "DBL");
        for (size_t i = 0; i < p.second.capacity; ++i) {
            if (p.second.data[i].isOccupied && !p.second.data[i].isDeleted) {
                f << " " << p.second.data[i].key << ":" << p.second.data[i].value;
            }
        }
        f << "\n";
    }

    for (auto& p : st.caches) {
        f << "CACHE " << p.first << " " << p.second.capacity;
        for (auto* n = p.second.list.head; n; n = n->next) {
            f << " " << n->value;
        }
        f << "\n";
    }
}

void LoadFromFile(const std::string& path, Storage& st) {
    std::ifstream f(path);
    if (!f.is_open()) return;
    std::string line;
    
    while (std::getline(f, line)) {
        std::istringstream iss(line);
        std::string type, name;
        if (!(iss >> type >> name)) continue;

        if (type == "SET") {
            MySet::Create(st.sets[name], 16, HashTable::Method::LINEAR);
            int key;
            while (iss >> key) MySet::Add(st.sets[name], key);
        } 
        else if (type == "HASH") {
            std::string methodStr;
            iss >> methodStr;
            HashTable::Method method = (methodStr == "LIN") ? HashTable::Method::LINEAR : HashTable::Method::DOUBLE;
            HashTable::Create(st.hashes[name], 16, method);
            
            std::string kv;
            while (iss >> kv) {
                size_t pos = kv.find(':');
                std::string k = kv.substr(0, pos);
                std::string v = kv.substr(pos + 1);
                HashTable::Insert(st.hashes[name], k, v);
            }
        } 
        else if (type == "CACHE") {
            size_t cap;
            iss >> cap;
            LRU::Create(st.caches[name], cap);
            
            std::vector<std::string> kvs;
            std::string kv;
            while (iss >> kv) kvs.push_back(kv);
            
            for (auto it = kvs.rbegin(); it != kvs.rend(); ++it) {
                size_t pos = it->find(':');
                int k = std::stoi(it->substr(0, pos));
                int v = std::stoi(it->substr(pos + 1));
                LRU::Set(st.caches[name], k, v);
            }
        }
    }
}

}