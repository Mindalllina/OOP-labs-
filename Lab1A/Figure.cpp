// Figure.cpp
#include "Figure.h"
#include <iostream>

static const double PI = 3.14159265358979;

Figure::Figure(double a, double b) : a_(a), b_(b) {}

bool Figure::isCircle() const { return b_ == 0; }

double Figure::area() const {
    if (isCircle()) return PI * a_ * a_;   // πr²
    return 0.5 * a_ * b_;                  // ½·h·a
}

void Figure::show() const {
    if (isCircle())
        std::cout << "Круг, радіус " << a_;
    else
        std::cout << "Трикутник, висота " << a_ << ", основа " << b_;
    std::cout << " -> площа = " << area() << '\n';
}
