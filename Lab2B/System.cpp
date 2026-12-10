// System.cpp
#include "System.h"
#include <iostream>

System::System(bool c1, bool c2, bool c3) : condition1_(c1), condition2_(c2), condition3_(c3) {}

// true, якщо condition1 і condition2 тут, а condition3 в іншому об'єкті — істина
bool System::operator&&(const System& other) const {
    return condition1_ && condition2_ && other.condition3_;
}

// true, якщо хоча б одна з шести умов істинна
bool operator||(const System& a, const System& b) {
    return a.condition1_ || a.condition2_ || a.condition3_ ||
           b.condition1_ || b.condition2_ || b.condition3_;
}

System& System::operator!() {
    condition3_ = !condition3_;
    return *this;
}

void System::show(const char* name) const {
    std::cout << name << ": condition1=" << condition1_ << ", condition2=" << condition2_
              << ", condition3=" << condition3_ << '\n';
}
