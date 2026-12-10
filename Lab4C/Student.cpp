// Student.cpp
#include "Student.h"
#include "BadMarkError.h"
#include "TextUtil.h"
#include <iomanip>

Student::Student() : group_(0), mark_(0.0f) {}

Student::Student(const std::string& name, const int group, const float mark)
    : name_(name), group_(group), mark_(0.0f) { setMark(mark); }

bool Student::input(std::istream& in) {
    std::string name; int group; float mark;
    if (!(in >> name >> group >> mark)) return false;    // кінець даних
    if (mark < 0.0f || mark > 5.0f) throw BadMarkError(mark);
    name_ = name; group_ = group; mark_ = mark;
    return true;
}

void Student::print(std::ostream& out) const {
    out << TextUtil::padRight(name_, 18) << " група " << std::left << std::setw(6) << group_
        << " бал " << std::fixed << std::setprecision(2) << mark_;
}

void Student::setMark(const float mark) {
    if (mark < 0.0f || mark > 5.0f) throw BadMarkError(mark);
    mark_ = mark;
}
