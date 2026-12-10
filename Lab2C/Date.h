// Date.h — ЛР2В: дата
#ifndef DATE_H
#define DATE_H
#include <iostream>

class Date {
private:
    int day_, month_, year_;
public:
    Date(int day = 1, int month = 1, int year = 2000);
    bool isLeapYear() const;
    int  daysInMonth() const;
    long daysFromStart() const;    // днів від початку "0-го року"

    friend long  operator-(const Date& a, const Date& b);   // різниця в днях
    friend bool  operator<(const Date& a, const Date& b);   // a раніше за b?
    friend Date& operator++(Date& d);                       // наступний день
    friend std::ostream& operator<<(std::ostream& out, const Date& d);
};
#endif
