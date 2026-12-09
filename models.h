#pragma once
#include <string>

struct Employee {
    int id = 0;
    std::string fullName;
    std::string position;
    std::string login = "user";
    std::string passwordHash = "hash";

    std::string toCsv() const {
        return std::to_string(id) + ";" + fullName + ";" + position + ";" + login + ";" + passwordHash;
    }
};

struct Passenger {
    int id = 0;
    std::string fullName;
    std::string passport;
    std::string login = "user";
    std::string passwordHash = "hash";

    std::string toCsv() const {
        return std::to_string(id) + ";" + fullName + ";" + passport + ";" + login + ";" + passwordHash;
    }
};

struct Ticket {
    int id = 0;
    int employeeId = 0;
    int passengerId = 0;
    std::string flight;
    std::string departure;
    double price = 0.0;

    std::string toCsv() const {
        return std::to_string(id) + ";" + std::to_string(employeeId) + ";" +
            std::to_string(passengerId) + ";" + flight + ";" + departure + ";" +
            std::to_string(price);
    }
};