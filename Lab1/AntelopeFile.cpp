// AntelopeFile.cpp
// Формат рядка у файлі: Назва Група Житло Чисельність
// Наприклад: Джейран A Азія 30000
#include "AntelopeFile.h"
#include <fstream>

int AntelopeFile::countRecords(const std::string& path) {
    std::ifstream in(path);
    if (!in) return -1;
    std::string name, habitat; char group; long population;
    int count = 0;
    while (in >> name >> group >> habitat >> population) ++count;
    return count;
}

int AntelopeFile::load(const std::string& path, Antelope* items, const int capacity) {
    std::ifstream in(path);
    if (!in) return 0;
    std::string name, habitat; char group; long population;
    int count = 0;
    while (count < capacity && in >> name >> group >> habitat >> population) {
        *(items + count) = Antelope(name, group, habitat, population); // конструктор з параметрами
        ++count;
    }
    return count;
}
