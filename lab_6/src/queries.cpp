#include "queries.hpp"
#include <iomanip>
#include <iostream>

void print_rows(const pqxx::result& result) {
    for (const auto& row : result) {
        for (pqxx::row::size_type i = 0; i < row.size(); ++i) {
            if (row[i].is_null()) std::cout << "NULL";
            else std::cout << row[i].as<std::string>();
            std::cout << '|';
        }
        std::cout << "\n";
    }
}

void schedule(pqxx::connection& con, const std::string& date) {
    pqxx::work transaction(con);
    auto result = transaction.exec_params(
        "SELECT s.start_time, f.title, h.name, s.price::float8 "
        "FROM sessions s "
        "JOIN films f ON f.id = s.film_id "
        "JOIN halls h ON h.id = s.hall_id "
        "WHERE s.start_time::date = $1::date "
        "ORDER BY s.start_time",
    date);
    std::cout << "film_title|tickets_count|revenue|\n";
    print_rows(result);
    transaction.commit();
}

void films_by_genre(pqxx::connection& con, const std::string& genre) {
    pqxx::work transaction(con);
    auto result = transaction.exec_params(
        "SELECT f.title, g.name, f.duration "
        "FROM films f "
        "JOIN genres g ON g.id = f.genre_id "
        "WHERE g.name = $1",
    genre);
    std::cout << "film_title|genre|duration|\n";
    print_rows(result);
    transaction.commit();
}

void revenue(pqxx::connection& con) {
    pqxx::work transaction(con);
    auto result = transaction.exec(
        "SELECT f.title, COUNT(t.id), SUM(s.price)::float8 "
        "FROM films f "
        "JOIN sessions s ON s.film_id = f.id "
        "JOIN tickets t ON t.session_id = s.id "
        "GROUP BY f.id, f.title "
        "ORDER BY SUM(s.price) DESC"
    );
    std::cout << "film_title|count|revenue|\n";
    print_rows(result);
    transaction.commit();
}

void films_without_sessions(pqxx::connection& con) {
    pqxx::work transaction(con);
    auto result = transaction.exec(
        "SELECT f.title, g.name, f.duration "
        "FROM films f "
        "JOIN genres g ON g.id = f.genre_id "
        "LEFT JOIN sessions s ON s.film_id = f.id "
        "WHERE s.id IS NULL"
    );
    std::cout << "film_title|genre|duration|\n";
    print_rows(result);
    transaction.commit();
}

void genres_film_count(pqxx::connection& con) {
    pqxx::work transaction(con);
    auto result = transaction.exec(
        "SELECT g.name, COUNT(f.id) "
        "FROM genres g "
        "LEFT JOIN films f ON f.genre_id = g.id "
        "GROUP BY g.id, g.name"
    );
    std::cout << "genre|films_count|\n";
    print_rows(result);
    transaction.commit();
}

void session_tickets(pqxx::connection& con) {
    pqxx::work transaction(con);
    auto result = transaction.exec(
        "SELECT f.title, s.start_time, h.name, COUNT(t.id) "
        "FROM sessions s "
        "JOIN films f ON f.id = s.film_id "
        "JOIN halls h ON h.id = s.hall_id "
        "LEFT JOIN tickets t ON t.session_id = s.id "
        "GROUP BY s.id, f.title, s.start_time, h.name"
    );
    std::cout << "film_title|session_start_time|hall_name|tickets_count|\n";
    print_rows(result);
    transaction.commit();
}

void above_average_price(pqxx::connection& con) {
    pqxx::work transaction(con);
    auto result = transaction.exec(
        "SELECT f.title, h.name, s.start_time, s.price::float8 "
        "FROM sessions s "
        "JOIN films f ON f.id = s.film_id "
        "JOIN halls h ON h.id = s.hall_id "
        "WHERE s.price > (SELECT AVG(price) FROM sessions) "
        "ORDER BY s.price DESC"
    );
    std::cout << "film_title|hall_name|session_start_time|price|\n";

    print_rows(result);
    transaction.commit();
}

void halls_sessions(pqxx::connection& con) {
    pqxx::work transaction(con);
    auto result = transaction.exec(
        "SELECT h.name, COUNT(s.id), MIN(s.start_time) "
        "FROM halls h "
        "FULL JOIN sessions s ON s.hall_id = h.id "
        "GROUP BY h.id, h.name"
    );
    std::cout << "hall_name|sessions_count|min_session_start_time|\n";

    print_rows(result);
    transaction.commit();
}

void sell_ticket(pqxx::connection& con, int session_id, unsigned seat) {
    pqxx::work transaction(con);
    auto result = transaction.exec_params(
        "INSERT INTO tickets (session_id, seat) "
        "SELECT s.id, $2 "
        "FROM sessions s "
        "JOIN halls h ON h.id = s.hall_id "
        "WHERE s.id = $1 AND $2 <= h.capacity "
        "RETURNING id, sold_at",
    session_id, seat);
    transaction.commit();

    if (result.empty()) {
        std::cout << "Failure";
        return;
    }

    std::cout << "Success:\nid=" << result[0]["id"].as<int>()
              << ", sessions=" << session_id
              << ", seat=" << seat
              << ", sold_at=" << result[0]["sold_at"].as<std::string>() << '\n';
}

void change_price(pqxx::connection& con, const std::string& title, double new_price) {
    pqxx::work transaction(con);
    auto result = transaction.exec_params(
        "UPDATE sessions "
        "SET price = $2::numeric "
        "WHERE film_id IN (SELECT id FROM films WHERE title = $1)",
    title, new_price);
    transaction.commit();

    std::cout << "Updated records: " << result.affected_rows() << '\n';
}