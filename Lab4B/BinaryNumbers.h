// BinaryNumbers.h — ЛР4Б: робота з бінарним файлом з 10 чисел БЕЗ масиву
#ifndef BINARY_NUMBERS_H
#define BINARY_NUMBERS_H
#include <string>
#include <ostream>
#include "FileOpenError.h"
#include "FileTooShortError.h"


class BinaryNumbers {
private:
    std::string path_;
public:
    static const int COUNT = 10;
    explicit BinaryNumbers(const std::string& path);
    void create(const int first) const;     // записати 10 чисел: first, first+1, ...
    int  readAt(const int index) const;     // прочитати число з позиції (0..9)
    void process() const;                    // головне завдання
    void print(std::ostream& out) const;     // вивести всі 10 чисел
};
#endif
