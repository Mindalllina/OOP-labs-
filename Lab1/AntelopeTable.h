// AntelopeTable.h — візуалізація: друк таблиці (відокремлено від логіки)
#ifndef ANTELOPE_TABLE_H
#define ANTELOPE_TABLE_H

#include "Antelope.h"
#include <string>

class AntelopeTable {
public:
    // друк масиву через show()
    static void print(const Antelope* items, const int count, const std::string& title);
    // друк масиву через get() — щоб використати всі get-функції
    static void printWithGetters(const Antelope* items, const int count, const std::string& title);
    static void printLegend();
};

#endif
