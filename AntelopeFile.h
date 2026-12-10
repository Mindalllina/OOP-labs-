// AntelopeFile.h — читання тестових даних з файлу
#ifndef ANTELOPE_FILE_H
#define ANTELOPE_FILE_H

#include "Antelope.h"
#include <string>

class AntelopeFile {
public:
    // повертає кількість записів у файлі (або -1, якщо файл не відкрився)
    static int countRecords(const std::string& path);
    // читає записи у вже виділений масив; повертає скільки прочитано
    static int load(const std::string& path, Antelope* items, const int capacity);
};

#endif
