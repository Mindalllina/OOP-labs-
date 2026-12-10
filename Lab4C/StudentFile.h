// StudentFile.h — робота з бінарним файлом STUDENTS.dat без масивів: усе безпосередньо у файлі
#ifndef STUDENT_FILE_H
#define STUDENT_FILE_H
#include "Student.h"
#include <string>
#include <ostream>

class StudentFile {
public:
    explicit StudentFile(const std::string& path);

    void create();                                    // створити порожній файл (стерти старий)
    void append(const Student& s);                    // додати в кінець (ios::app)
    void printAll(std::ostream& out) const;
    void updateMark(const std::string& name, const float mark);   // seekg/seekp, без переписування
    void remove(const std::string& name);             // через тимчасовий файл
    int  printByMinMark(std::ostream& out, const float minMark) const;  // повертає кількість знайдених
    int  printByGroup(std::ostream& out, const int group) const;
    int  count() const;

private:
    struct Record {                                   // запис фіксованого розміру
        char  name[48];
        int   group;
        float mark;
    };
    std::string path_;

    static Record   toRecord(const Student& s);
    static Student  fromRecord(const Record& r);
};
#endif
