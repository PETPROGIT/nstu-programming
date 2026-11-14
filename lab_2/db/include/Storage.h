#pragma once
#include "Set.h"
#include "HashTable.h"
#include "LRUCache.h"
#include <map>
#include <string>

namespace Db {

struct Storage {
    std::map<std::string, MySet::Set> sets;
    std::map<std::string, HashTable::HashTable> hashes;
    std::map<std::string, LRU::Cache> caches;
};

void ClearStorage(Storage& st);

}