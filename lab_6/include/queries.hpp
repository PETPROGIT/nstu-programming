#pragma once

#include <pqxx/pqxx>
#include <string>

void print_rows(const pqxx::result& result);
void schedule(pqxx::connection& con, const std::string& date);
void films_by_genre(pqxx::connection& con, const std::string& genre);
void revenue(pqxx::connection& con);
void films_without_sessions(pqxx::connection& con);
void genres_film_count(pqxx::connection& con);
void session_tickets(pqxx::connection& con);
void above_average_price(pqxx::connection& con);
void halls_sessions(pqxx::connection& con);
void sell_ticket(pqxx::connection& con, int session_id, unsigned seat);
void change_price(pqxx::connection& con, const std::string& title, double new_price);

void all_films(pqxx::connection& con);