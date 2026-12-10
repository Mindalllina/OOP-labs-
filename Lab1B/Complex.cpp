// Complex.cpp
#include "Complex.h"
#include <iostream>

Complex::Complex() : r_(0), m_(0) {}
Complex::Complex(double r, double m) : r_(r), m_(m) {}

void Complex::init(const double r, const double m) { r_ = r; m_ = m; }
void Complex::addToReal(const int value) { r_ += value; }
void Complex::addToImag(const int value) { m_ += value; }

Complex Complex::add(const Complex& other) const {
    return Complex(r_ + other.r_, m_ + other.m_);
}

void Complex::show() const {
    std::cout << r_ << (m_ < 0 ? " - " : " + ") << (m_ < 0 ? -m_ : m_) << "i\n";
}
