#include "db.hpp"
#include "queries.hpp"
#include <iostream>
#include <string>

int main() {
    pqxx::connection con = connect();

    std::cout << "1 - schedule\n"
              << "2 - films_by_genre\n"
              << "3 - revenue\n"
              << "4 - films_without_sessions\n"
              << "5 - genres_film_count\n"
              << "6 - session_tickets\n"
              << "7 - above_average_price\n"
              << "8 - halls_sessions\n"
              << "9 - sell_ticket\n"
              << "10 - change_price\n\n"
              << "Choose a query: ";

    int choice;
    std::cin >> choice;
    std::cout << '\n';

    switch (choice) {
        case 1: {
            std::cout << "Date (YYYY-MM-DD): ";
            std::string date;
            std::cin >> date;
            std::cout << '\n';
            schedule(con, date);
            break;
        }
        case 2: {
            std::cout << "Genre: ";
            std::string genre;
            std::cin >> genre;
            std::cout << '\n';
            films_by_genre(con, genre);
            break;
        }
        case 3: revenue(con); break;
        case 4: films_without_sessions(con); break;
        case 5: genres_film_count(con); break;
        case 6: session_tickets(con); break;
        case 7: above_average_price(con); break;
        case 8: halls_sessions(con); break;
        case 9: {
            std::cout << "Session_id: ";
            int session_id, seat;
            std::cin >> session_id;
            std::cout << "\nSeat: ";
            std::cin >> seat;
            std::cout << '\n';
            sell_ticket(con, session_id, seat);
            break;
        }
        case 10: {
            std::cout << "Film_title: ";
            std::string title;
            int new_price;
            std::cin >> title;
            std::cout << "\nNew_price: ";
            std::cin >> new_price;
            std::cout << '\n';

            change_price(con, title, new_price);
            break;
        }
        default: std::cout << "Undefined query\n";
    }

    return 0;
}