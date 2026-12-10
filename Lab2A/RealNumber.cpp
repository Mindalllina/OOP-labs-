// RealNumber.cpp
#include "RealNumber.h"

int RealNumber::count_ = 0;

RealNumber::RealNumber(double v) : value_(v) { ++count_; }
RealNumber::RealNumber(const RealNumber& other) : value_(other.value_) { ++count_; }
RealNumber::~RealNumber() { --count_; }

RealNumber& RealNumber::operator=(const RealNumber& other) {
    if (this != &other) value_ = other.value_;
    return *this;
}

RealNumber RealNumber::operator/(const RealNumber& o) const {
    if (o.value_ == 0) { std::cout << "(ділення на 0 — повертаю 0)\n"; return RealNumber(0); }
    return RealNumber(value_ / o.value_);
}

bool operator!=(const RealNumber& a, const RealNumber& b) { return a.value_ != b.value_; }
bool operator>(const RealNumber& a, const RealNumber& b)  { return a.value_ >  b.value_; }
bool operator>=(const RealNumber& a, const RealNumber& b) { return a.value_ >= b.value_; }

RealNumber& operator++(RealNumber& a)      { a.value_ += 1; return a; }
RealNumber  operator++(RealNumber& a, int) { RealNumber old(a); a.value_ += 1; return old; }
RealNumber& operator--(RealNumber& a)      { a.value_ -= 1; return a; }
RealNumber  operator--(RealNumber& a, int) { RealNumber old(a); a.value_ -= 1; return old; }

std::ostream& operator<<(std::ostream& out, const RealNumber& a) { return out << a.value_; }
std::istream& operator>>(std::istream& in, RealNumber& a)        { return in >> a.value_; }
