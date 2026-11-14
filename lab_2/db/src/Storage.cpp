#include "Storage.h"

namespace Db {

void ClearStorage(Storage& st) {
    for (auto& p : st.sets) MySet::Clear(p.second);
    for (auto& p : st.hashes) HashTable::Clear(p.second);
    for (auto& p : st.caches) LRU::Clear(p.second);
}

}