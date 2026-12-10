// Date.cpp
#include "Date.h"

Date::Date(int day, int month, int year) : day_(day), month_(month), year_(year) {}

bool Date::isLeapYear() const {
    return (year_ % 4 == 0 && year_ % 100 != 0) || year_ % 400 == 0;
}

int Date::daysInMonth() const {
    switch (month_) {
        case 2: return isLeapYear() ? 29 : 28;
        case 4: case 6: case 9: case 11: return 30;
        default: return 31;
    }
}

long Date::daysFromStart() const {
    long days = 0;
    for (int y = 0; y < year_; ++y)
        days += Date(1, 1, y).isLeapYear() ? 366 : 365;
    for (int m = 1; m < month_; ++m)
        days += Date(1, m, year_).daysInMonth();
    return days + day_;
}

long operator-(const Date& a, const Date& b) { return a.daysFromStart() - b.daysFromStart(); }
bool operator<(const Date& a, const Date& b) { return a.daysFromStart() < b.daysFromStart(); }

Date& operator++(Date& d) {
    ++d.day_;
    if (d.day_ > d.daysInMonth()) {        // перехід місяця
        d.day_ = 1;
        ++d.month_;
        if (d.month_ > 12) { d.month_ = 1; ++d.year_; }   // перехід року
    }
    return d;
}

std::ostream& operator<<(std::ostream& out, const Date& d) {
    return out << (d.day_ < 10 ? "0" : "") << d.day_ << '.'
               << (d.month_ < 10 ? "0" : "") << d.month_ << '.' << d.year_;
}
