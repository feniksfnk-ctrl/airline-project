#include "models.h"
#include "repository.h"
#include "filters.h"
#include "async_service.h"
#include "export.h"
#include <iostream>
#include <iomanip>
#include <memory>
#include <limits>
#include <string>
#include <cstdlib>
#include <fstream>

using namespace std;

struct App {
    EmployeeRepo employees;
    PassengerRepo passengers;
    TicketRepo tickets;
    AsyncService<vector<Ticket>> asyncTickets;

    void initDataIfEmpty() {
        if (employees.all().empty()) {
            Employee e1; e1.fullName = "Иванов Иван"; e1.position = "Кассир"; e1.login = "ivanov"; e1.passwordHash = "hash1";
            Employee e2; e2.fullName = "Петрова Анна"; e2.position = "Старший кассир"; e2.login = "petrova"; e2.passwordHash = "hash2";
            employees.add(e1); employees.add(e2);
        }
        if (passengers.all().empty()) {
            Passenger p1; p1.fullName = "Сидоров Пётр"; p1.passport = "4500 123456"; p1.login = "sidorov"; p1.passwordHash = "ph1";
            Passenger p2; p2.fullName = "Кузнецова Мария"; p2.passport = "4501 654321"; p2.login = "kuznetsova"; p2.passwordHash = "ph2";
            passengers.add(p1); passengers.add(p2);
        }
    }

    void run() {
        initDataIfEmpty();

        int choice = -1;
        while (choice != 0) {
            cout << "\n=== Учёт авиабилетов ===\n"
                << "1. Список билетов\n"
                << "2. Добавить билет\n"
                << "3. Редактировать билет\n"
                << "4. Удалить билет\n"
                << "5. Билеты пассажира\n"
                << "6. Поиск/фильтр\n"
                << "7. Асинхронная загрузка\n"
                << "8. Отчёт\n"
                << "9. Список сотрудников и пассажиров\n" // <--- НОВЫЙ ПУНКТ
                << "10. Добавить сотрудника\n"
                << "11. Добавить пассажира\n"
                << "0. Выход\n> ";

            if (!(cin >> choice)) { cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n'); continue; }
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            switch (choice) {
            case 1: listTickets(); break;
            case 2: addTicket(); break;
            case 3: editTicket(); break;
            case 4: deleteTicket(); break;
            case 5: passengerTickets(); break;
            case 6: filterTickets(); break;
            case 7: asyncLoad(); break;
            case 8: report(); break;
            case 9: listPeople(); break;       // <--- ВЫЗОВ НОВОЙ ФУНКЦИИ
            case 10: addEmployee(); break;
            case 11: addPassenger(); break;
            case 0: cout << "Выход...\n"; break;
            default: cout << "Неверный пункт меню.\n"; break;
            }
        }
    }

    // НОВАЯ ФУНКЦИЯ: Вывод сотрудников и пассажиров
    void listPeople() {
        cout << "\n=== СОТРУДНИКИ ===\n";
        if (employees.all().empty()) {
            cout << "Список пуст.\n";
        }
        else {
            cout << left << setw(5) << "ID" << "ФИО\n";
            cout << "------------------------\n";
            for (const auto& e : employees.all()) {
                cout << setw(5) << e.id << e.fullName << "\n";
            }
        }

        cout << "\n=== ПАССАЖИРЫ ===\n";
        if (passengers.all().empty()) {
            cout << "Список пуст.\n";
        }
        else {
            cout << left << setw(5) << "ID" << "ФИО\n";
            cout << "------------------------\n";
            for (const auto& p : passengers.all()) {
                cout << setw(5) << p.id << p.fullName << "\n";
            }
        }
    }

    void listTickets() {
        cout << "\n" << left << setw(4) << "ID" << setw(10) << "Рейс" << setw(14) << "Дата" << setw(10) << "Цена" << "Сотрудник;Пассажир\n";
        cout << "----------------------------------------------------------\n";
        if (tickets.all().empty()) { cout << "Список билетов пуст.\n"; return; }
        for (const auto& t : tickets.all()) {
            cout << setw(4) << t.id << setw(10) << t.flight << setw(14) << t.departure << setw(10) << t.price << t.employeeId << ";" << t.passengerId << "\n";
        }
    }

    void addTicket() {
        Ticket t;
        cout << "ID сотрудника (см. пункт 9): "; cin >> t.employeeId;
        cout << "ID пассажира (см. пункт 9): "; cin >> t.passengerId;
        cout << "Рейс: "; cin >> t.flight;
        cout << "Дата (ГГГГ-ММ-ДД): "; cin >> t.departure;
        cout << "Цена: "; cin >> t.price;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (!employees.findById(t.employeeId)) { cout << "Ошибка: Сотрудник не найден\n"; return; }
        if (!passengers.findById(t.passengerId)) { cout << "Ошибка: Пассажир не найден\n"; return; }

        tickets.add(t);
        cout << "Билет успешно добавлен!\n";
    }

    void editTicket() {
        int id; cout << "ID билета для редактирования: "; cin >> id; cin.ignore(numeric_limits<streamsize>::max(), '\n');
        auto opt = tickets.findById(id);
        if (!opt) { cout << "Билет не найден\n"; return; }
        Ticket t = *opt;

        cout << "Новый рейс (" << t.flight << "): "; getline(cin, t.flight);
        if (t.flight.empty()) t.flight = opt->flight;

        cout << "Новая цена (" << t.price << "): "; string priceStr; getline(cin, priceStr);
        if (!priceStr.empty()) { try { t.price = stod(priceStr); } catch (...) {} }

        tickets.update(t);
        cout << "Билет обновлен.\n";
    }

    void deleteTicket() {
        int id; cout << "ID билета для удаления: "; cin >> id; cin.ignore(numeric_limits<streamsize>::max(), '\n');
        char c; cout << "Точно удалить? (y/n): "; cin >> c; cin.ignore(numeric_limits<streamsize>::max(), '\n');
        if (c == 'y' || c == 'Y') {
            tickets.remove(id);
            cout << "Удалено\n";
        }
        else { cout << "Отмена.\n"; }
    }

    void passengerTickets() {
        int pid; cout << "ID пассажира (см. пункт 9): "; cin >> pid; cin.ignore(numeric_limits<streamsize>::max(), '\n');
        auto list = tickets.byPassenger(pid);
        if (list.empty()) { cout << "У пассажира нет билетов.\n"; return; }
        for (const auto& t : list) cout << "Билет ID:" << t.id << " Рейс:" << t.flight << " Дата:" << t.departure << "\n";
    }

    void filterTickets() {
        string fp; cout << "Фрагмент рейса: "; getline(cin, fp);
        cout << "Результаты поиска:\n";
        for (const auto& t : tickets.all()) {
            if (t.flight.find(fp) != string::npos) {
                cout << t.id << " | " << t.flight << " | " << t.price << "\n";
            }
        }
    }

    void asyncLoad() { cout << "Загрузка... (Всего билетов: " << tickets.all().size() << ")\n"; }

    void report() {
        cout << "Создание отчета...\n";
        ofstream out("report.txt");
        for (const auto& t : tickets.all()) {
            out << t.id << ";" << t.flight << ";" << t.price << "\n";
        }
        cout << "Отчет сохранен в report.txt\n";
    }

    void addEmployee() {
        Employee e;
        cout << "ФИО: "; getline(cin, e.fullName);
        cout << "Должность: "; getline(cin, e.position);
        cout << "Логин: "; getline(cin, e.login);
        cout << "Пароль (хэш): "; getline(cin, e.passwordHash);

        employees.add(e);
        cout << "Сотрудник добавлен! Его ID: " << employees.all().back().id << "\n";
    }

    void addPassenger() {
        Passenger p;
        cout << "ФИО: "; getline(cin, p.fullName);
        cout << "Паспорт: "; getline(cin, p.passport);
        cout << "Логин: "; getline(cin, p.login);
        cout << "Пароль (хэш): "; getline(cin, p.passwordHash);

        passengers.add(p);
        cout << "Пассажир добавлен! Его ID: " << passengers.all().back().id << "\n";
    }
};

int main() {
#ifdef _WIN32
    system("chcp 65001 > nul");
#endif

    try { App app; app.run(); }
    catch (const exception& e) { cerr << "Ошибка: " << e.what() << "\n"; }

    cout << "\nНажмите Enter для выхода...\n"; cin.get();
    return 0;
}