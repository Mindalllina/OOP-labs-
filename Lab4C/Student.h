// Student.h — студент: прізвище та ініціали, група, середній бал (ЛР4В*)
#ifndef STUDENT_H
#define STUDENT_H
#include <string>
#include <istream>
#include <ostream>

class Student {
public:
    Student();
    Student(const std::string& name, const int group, const float mark);

    bool input(std::istream& in);            // введення (з клавіатури або тестового файлу)
    void print(std::ostream& out) const;     // виведення одного рядка
    const std::string& getName() const { return name_; }
    int   getGroup() const { return group_; }
    float getMark() const { return mark_; }
    void  setMark(const float mark);

private:
    std::string name_;
    int   group_;
    float mark_;
};
#endif
