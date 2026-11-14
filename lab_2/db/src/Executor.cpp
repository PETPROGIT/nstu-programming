#include "Executor.h"
#include <iostream>

namespace Db {

void Execute(Storage& st, Command cmd, const std::string& name, const std::vector<std::string>& args) {
    switch (cmd) {
    case Command::SETCREATE:
        MySet::Create(st.sets[name], 16, HashTable::Method::LINEAR);
        std::cout << "-> CREATED SET " << name << "\n";
        break;
    case Command::SETADD:
        MySet::Add(st.sets[name], std::stoi(args[0]));
        std::cout << "-> " << args[0] << "\n";
        break;
    case Command::SETDEL: {
        int removed = MySet::Del(st.sets[name], std::stoi(args[0]));
        std::cout << "-> " << removed << "\n";
        break;
    }
    case Command::SETAT:
        std::cout << "-> " << (MySet::At(st.sets[name], std::stoi(args[0])) ? "TRUE" : "FALSE") << "\n";
        break;
    case Command::SETUNION:
        MySet::Create(st.sets[name], 16, HashTable::Method::LINEAR);
        MySet::Union(st.sets[name], st.sets[args[0]], st.sets[args[1]]);
        std::cout << "-> UNION SAVED IN " << name << "\n";
        break;
    case Command::SETINTERSECTION:
        MySet::Create(st.sets[name], 16, HashTable::Method::LINEAR);
        MySet::Intersection(st.sets[name], st.sets[args[0]], st.sets[args[1]]);
        std::cout << "-> INTERSECTION SAVED IN " << name << "\n";
        break;
    case Command::SETDIFFERENCE:
        MySet::Create(st.sets[name], 16, HashTable::Method::LINEAR);
        MySet::Difference(st.sets[name], st.sets[args[0]], st.sets[args[1]]);
        std::cout << "-> DIFFERENCE SAVED IN " << name << "\n";
        break;

    case Command::HCREATE: {
        HashTable::Method m = (args[0] == "LIN") ? HashTable::Method::LINEAR : HashTable::Method::DOUBLE;
        HashTable::Create(st.hashes[name], 16, m);
        std::cout << "-> CREATED HASH " << name << "\n";
        break;
    }
    case Command::HINSERT:
        HashTable::Insert(st.hashes[name], args[0], args[1]);
        std::cout << "-> " << args[0] << ':' << args[1] << "\n";
        break;
    case Command::HGET: {
        std::string out;
        if (HashTable::Find(st.hashes[name], args[0], out))
            std::cout << "-> " << out << "\n";
        else
            std::cout << "-> NOT FOUND\n";
        break;
    }
    case Command::HDEL: {
        std::string removed = HashTable::Remove(st.hashes[name], args[0]);
        std::cout << "-> " << removed << "\n";
        break;
    }

    case Command::CCREATE:
        LRU::Create(st.caches[name], std::stoi(args[0]));
        std::cout << "-> CREATED CACHE " << name << "\n";
        break;
    case Command::CSET:
        LRU::Set(st.caches[name], std::stoi(args[0]), std::stoi(args[1]));
        std::cout << "-> " << std::stoi(args[0]) << ':' << std::stoi(args[1]) << "\n";
        break;
    case Command::CGET:
        std::cout << "-> " << LRU::Get(st.caches[name], std::stoi(args[0])) << "\n";
        break;

    case Command::UNKNOWN:
        std::cout << "-> UNKNOWN COMMAND\n";
        break;
    }
}

}