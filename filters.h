#pragma once
#include "models.h"
#include <optional>
#include <string>

template <typename T>
struct BaseFilter {
    virtual ~BaseFilter() = default;
    virtual bool operator()(const T& e) const = 0;
};

struct TicketFilter : BaseFilter<Ticket> {
    std::string flightPart;
    std::optional<int> passengerId;
    std::optional<int> employeeId;
    std::optional<double> minPrice;

    bool operator()(const Ticket& t) const override {
        if (!flightPart.empty() && t.flight.find(flightPart) == std::string::npos) return false;
        if (passengerId && t.passengerId != *passengerId) return false;
        if (employeeId && t.employeeId != *employeeId) return false;
        if (minPrice && t.price < *minPrice) return false;
        return true;
    }
};

struct PassengerFilter : BaseFilter<Passenger> {
    std::string namePart;
    bool operator()(const Passenger& p) const override {
        return namePart.empty() || p.fullName.find(namePart) != std::string::npos;
    }
};

struct EmployeeFilter : BaseFilter<Employee> {
    std::string namePart;
    bool operator()(const Employee& e) const override {
        return namePart.empty() || e.fullName.find(namePart) != std::string::npos;
    }
};