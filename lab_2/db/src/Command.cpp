#include "Command.h"
#include <map>

namespace Db {

Command ParseCommand(const std::string& s) {
    static const std::map<std::string, Command> table = {
        {"SETCREATE", Command::SETCREATE}, {"SETADD", Command::SETADD},
        {"SETDEL", Command::SETDEL}, {"SETAT", Command::SETAT},
        {"SETUNION", Command::SETUNION}, {"SETINTERSECTION", Command::SETINTERSECTION},
        {"SETDIFFERENCE", Command::SETDIFFERENCE},
        
        {"HCREATE", Command::HCREATE}, {"HINSERT", Command::HINSERT},
        {"HGET", Command::HGET}, {"HDEL", Command::HDEL},
        
        {"CCREATE", Command::CCREATE}, {"CSET", Command::CSET},
        {"CGET", Command::CGET}
    };
    auto it = table.find(s);
    return (it != table.end()) ? it->second : Command::UNKNOWN;
}

}