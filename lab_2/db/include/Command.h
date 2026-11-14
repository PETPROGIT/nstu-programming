#pragma once
#include <string>

namespace Db {

enum class Command {
    SETCREATE, SETADD, SETDEL, SETAT,
    SETUNION, SETINTERSECTION, SETDIFFERENCE,
    HCREATE, HINSERT, HGET, HDEL,
    CCREATE, CSET, CGET,
    UNKNOWN
};

Command ParseCommand(const std::string& s);

}