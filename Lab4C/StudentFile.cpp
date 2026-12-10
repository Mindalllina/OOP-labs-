// StudentFile.cpp
#include "StudentFile.h"
#include "FileOpenError.h"
#include "NotFoundError.h"
#include <fstream>
#include <cstdio>     // std::remove, std::rename
#include <cstring>    // std::strncpy

StudentFile::StudentFile(const std::string& path) : path_(path) {}

StudentFile::Record StudentFile::toRecord(const Student& s) {
    Record r{};
    std::strncpy(r.name, s.getName().c_str(), sizeof(r.name) - 1);
    r.group = s.getGroup();
    r.mark = s.getMark();
    return r;
}

Student StudentFile::fromRecord(const Record& r) {
    return Student(r.name, r.group, r.mark);
}

void StudentFile::create() {
    std::ofstream out(path_, std::ios::binary | std::ios::trunc);
    if (!out) throw FileOpenError(true);
}

void StudentFile::append(const Student& s) {
    std::fstream f(path_, std::ios::binary | std::ios::out | std::ios::app);
    if (!f) throw FileOpenError(true);
    const Record r = toRecord(s);
    f.seekp(0, std::ios::end);
    f.write(reinterpret_cast<const char*>(&r), sizeof(r));
}

void StudentFile::printAll(std::ostream& out) const {
    std::fstream f(path_, std::ios::binary | std::ios::in);
    if (!f) throw FileOpenError(false);
    Record r;
    int n = 0;
    while (f.read(reinterpret_cast<char*>(&r), sizeof(r))) {   // читаємо по одному запису
        out << ++n << ". ";
        fromRecord(r).print(out);
        out << '\n';
    }
}

int StudentFile::count() const {
    std::fstream f(path_, std::ios::binary | std::ios::in | std::ios::ate);
    if (!f) throw FileOpenError(false);
    return static_cast<int>(f.tellg() / static_cast<std::streamoff>(sizeof(Record)));
}

void StudentFile::updateMark(const std::string& name, const float mark) {
    std::fstream f(path_, std::ios::binary | std::ios::in | std::ios::out);
    if (!f) throw FileOpenError(false);
    Student check(name, 0, mark);                     // перевірка балу через метод класу (може кинути BadMarkError)
    Record r;
    std::streamoff pos = 0;
    while (f.seekg(pos), f.read(reinterpret_cast<char*>(&r), sizeof(r))) {
        if (name == r.name) {
            r.mark = check.getMark();
            f.seekp(pos);                             // повертаємось на початок цього запису
            f.write(reinterpret_cast<const char*>(&r), sizeof(r));   // переписуємо лише його
            return;
        }
        pos += sizeof(r);
    }
    throw NotFoundError(name);
}

void StudentFile::remove(const std::string& name) {
    const std::string tmpPath = path_ + ".tmp";
    bool found = false;
    {
        std::fstream in(path_, std::ios::binary | std::ios::in);
        if (!in) throw FileOpenError(false);
        std::fstream tmp(tmpPath, std::ios::binary | std::ios::out | std::ios::trunc);
        if (!tmp) throw FileOpenError(true);
        Record r;
        while (in.read(reinterpret_cast<char*>(&r), sizeof(r))) {
            if (!found && name == r.name) { found = true; continue; }   // цей не копіюємо
            tmp.write(reinterpret_cast<const char*>(&r), sizeof(r));
        }
    }                                                 // файли закриваються тут
    if (!found) { std::remove(tmpPath.c_str()); throw NotFoundError(name); }
    std::remove(path_.c_str());                       // старий файл видаляємо
    std::rename(tmpPath.c_str(), path_.c_str());      // тимчасовий стає STUDENTS.dat
}

int StudentFile::printByMinMark(std::ostream& out, const float minMark) const {
    std::fstream f(path_, std::ios::binary | std::ios::in);
    if (!f) throw FileOpenError(false);
    Record r; int found = 0;
    while (f.read(reinterpret_cast<char*>(&r), sizeof(r)))
        if (r.mark > minMark) { fromRecord(r).print(out); out << '\n'; ++found; }
    return found;
}

int StudentFile::printByGroup(std::ostream& out, const int group) const {
    std::fstream f(path_, std::ios::binary | std::ios::in);
    if (!f) throw FileOpenError(false);
    Record r; int found = 0;
    while (f.read(reinterpret_cast<char*>(&r), sizeof(r)))
        if (r.group == group) { fromRecord(r).print(out); out << '\n'; ++found; }
    return found;
}
