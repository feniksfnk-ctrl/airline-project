#pragma once
#include "models.h"
#include <fstream>
#include <functional>
#include <atomic>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

struct Progress {
    std::function<void(int percent)> onProgress;
    std::shared_ptr<std::atomic<bool>> cancel;
};

inline void report(const Progress& p, int percent) {
    if (p.cancel && p.cancel->load()) throw std::runtime_error("Отменено");
    if (p.onProgress) p.onProgress(percent);
}

inline void exportExcel(const std::string& path,
    const std::vector<Ticket>& tickets,
    const Progress& prog) {
    std::ofstream f(path);
    f << "ID;Рейс;Дата;Цена;СотрудникID;ПассажирID\n";
    int i = 0;
    for (const auto& t : tickets) {
        f << t.id << ";" << t.flight << ";" << t.departure << ";"
            << t.price << ";" << t.employeeId << ";" << t.passengerId << "\n";
        report(prog, 100 * ++i / static_cast<int>(tickets.size()));
    }
}

inline void exportWord(const std::string& path,
    const std::string& tpl,
    const std::vector<Ticket>& tickets,
    const Progress& prog) {
    std::ofstream f(path);
    f << "<html><body><h1>Отчёт по билетам</h1><table border=1>";
    f << "<tr><th>ID</th><th>Рейс</th><th>Дата</th><th>Цена</th></tr>";
    int i = 0;
    for (const auto& t : tickets) {
        f << "<tr><td>" << t.id << "</td><td>" << t.flight << "</td><td>"
            << t.departure << "</td><td>" << t.price << "</td></tr>";
        report(prog, 100 * ++i / static_cast<int>(tickets.size()));
    }
    f << "</table><p>Шаблон: " << tpl << "</p></body></html>";
}

inline void exportTxt(const std::string& path,
    const std::vector<Ticket>& tickets,
    const Progress& prog) {
    std::ofstream f(path);
    int i = 0;
    for (const auto& t : tickets) {
        f << t.id << " | " << t.flight << " | " << t.departure
            << " | " << t.price << "\n";
        report(prog, 100 * ++i / static_cast<int>(tickets.size()));
    }
}