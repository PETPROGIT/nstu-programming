#include "db.hpp"
#include <cstdlib>
#include <stdexcept>
#include <string>

pqxx::connection connect() {
    const char* pass = std::getenv("DB_PASSWORD");
    if (pass == nullptr || std::string(pass).empty()) {
        throw std::runtime_error("undefined DB_PASSWORD");
    }
    return pqxx::connection("postgresql://postgres:" + std::string(pass) + "@localhost:5432/cinema");
}