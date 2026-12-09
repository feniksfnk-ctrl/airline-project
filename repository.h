#pragma once
#include "models.h"
#include <vector>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <optional>
#include <string>
#include <iostream>
#include <cctype>

// Базовый шаблонный класс (Лаб. 5)
template <typename T>
class Repository {
protected:
    std::vector<T> items_;
    std::string path_;

    void load() {
        items_.clear();
        std::ifstream in(path_);
        if (!in) return;
        std::string line;
        while (std::getline(in, line)) {
            if (line.empty()) continue;
            if (line.size() >= 3 && (unsigned char)line[0] == 0xEF && (unsigned char)line[1] == 0xBB && (unsigned char)line[2] == 0xBF)
                line = line.substr(3);
            while (!line.empty() && (line.back() == '\r' || line.back() == '\n' || line.back() == ' '))
                line.pop_back();
            if (line.empty()) continue;

            std::stringstream ss(line);
            std::string tok;
            std::vector<std::string> f;
            while (std::getline(ss, tok, ';')) {
                tok.erase(std::remove(tok.begin(), tok.end(), '\r'), tok.end());
                tok.erase(std::remove(tok.begin(), tok.end(), '\n'), tok.end());
                f.push_back(tok);
            }
            try {
                if (!f.empty()) items_.push_back(parse(f));
            }
            catch (...) {}
        }
    }

    void save() {
        std::ofstream out(path_, std::ios::trunc);
        for (const auto& e : items_) {
            out << e.toCsv() << "\n";
        }
    }

    int nextId() const {
        int mx = 0;
        for (const auto& e : items_) mx = std::max(mx, e.id);
        return mx + 1;
    }

    virtual T parse(const std::vector<std::string>& f) = 0;

public:
    const std::vector<T>& all() const { return items_; }

    void add(T entity) {
        entity.id = nextId();
        items_.push_back(entity);
        save();
    }

    std::optional<T> findById(int id) const {
        auto it = std::find_if(items_.begin(), items_.end(), [&](const T& e) { return e.id == id; });
        if (it != items_.end()) return *it;
        return std::nullopt;
    }

    void update(const T& entity) {
        for (auto& item : items_) {
            if (item.id == entity.id) {
                item = entity;
                save();
                break;
            }
        }
    }

    void remove(int id) {
        auto it = std::remove_if(items_.begin(), items_.end(), [&](const T& e) { return e.id == id; });
        if (it != items_.end()) {
            items_.erase(it, items_.end());
            save();
        }
    }

    template <typename Filter>
    std::vector<T> query(const Filter& filter) const {
        std::vector<T> res;
        for (const auto& e : items_) if (filter(e)) res.push_back(e);
        return res;
    }
};

// --- Наследники ---

class EmployeeRepo : public Repository<Employee> {
public:
    EmployeeRepo() { path_ = "employees.csv"; load(); }
protected:
    Employee parse(const std::vector<std::string>& f) override {
        Employee e;
        if (f.size() >= 5) {
            try {
                e.id = std::stoi(f[0]);
                e.fullName = f[1]; e.position = f[2]; e.login = f[3]; e.passwordHash = f[4];
            }
            catch (...) { e.id = 0; }
        }
        return e;
    }
};

class PassengerRepo : public Repository<Passenger> {
public:
    PassengerRepo() { path_ = "passengers.csv"; load(); }
protected:
    Passenger parse(const std::vector<std::string>& f) override {
        Passenger p;
        if (f.size() >= 5) {
            try {
                p.id = std::stoi(f[0]);
                p.fullName = f[1]; p.passport = f[2]; p.login = f[3]; p.passwordHash = f[4];
            }
            catch (...) { p.id = 0; }
        }
        return p;
    }
};

class TicketRepo : public Repository<Ticket> {
public:
    TicketRepo() { path_ = "tickets.csv"; load(); }

    // Специфичный метод для Лаб. 6 (билеты пассажира)
    std::vector<Ticket> byPassenger(int pid) const {
        return query([&](const Ticket& t) { return t.passengerId == pid; });
    }

protected:
    Ticket parse(const std::vector<std::string>& f) override {
        Ticket t;
        if (f.size() >= 6) {
            try {
                t.id = std::stoi(f[0]);
                t.employeeId = std::stoi(f[1]);
                t.passengerId = std::stoi(f[2]);
                t.flight = f[3];
                t.departure = f[4];
                t.price = std::stod(f[5]);
            }
            catch (...) { t.id = 0; }
        }
        return t;
    }
};