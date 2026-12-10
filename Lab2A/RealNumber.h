// RealNumber.h — ЛР2А
#ifndef REAL_NUMBER_H
#define REAL_NUMBER_H
#include <iostream>

class RealNumber {
private:
    double value_;
    static int count_;          // скільки об'єктів існує зараз
public:
    RealNumber(double v = 0);
    RealNumber(const RealNumber& other);
    ~RealNumber();

    double get() const { return value_; }
    static int getCount() { return count_; }

    RealNumber& operator=(const RealNumber& other);

    // порівняння — методи класу
    bool operator==(const RealNumber& o) const { return value_ == o.value_; }
    bool operator<(const RealNumber& o) const  { return value_ <  o.value_; }
    bool operator<=(const RealNumber& o) const { return value_ <= o.value_; }
    // порівняння — дружні
    friend bool operator!=(const RealNumber& a, const RealNumber& b);
    friend bool operator>(const RealNumber& a, const RealNumber& b);
    friend bool operator>=(const RealNumber& a, const RealNumber& b);

    // арифметика — методи класу
    RealNumber operator+(const RealNumber& o) const { return RealNumber(value_ + o.value_); }
    RealNumber operator-(const RealNumber& o) const { return RealNumber(value_ - o.value_); }
    RealNumber operator*(const RealNumber& o) const { return RealNumber(value_ * o.value_); }
    RealNumber operator/(const RealNumber& o) const;

    // ++ та -- — дружні (префіксні та постфіксні)
    friend RealNumber& operator++(RealNumber& a);        // ++a
    friend RealNumber  operator++(RealNumber& a, int);   // a++
    friend RealNumber& operator--(RealNumber& a);        // --a
    friend RealNumber  operator--(RealNumber& a, int);   // a--

    friend std::ostream& operator<<(std::ostream& out, const RealNumber& a);
    friend std::istream& operator>>(std::istream& in, RealNumber& a);
};
#endif
