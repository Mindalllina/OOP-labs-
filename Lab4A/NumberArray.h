// NumberArray.h — ЛР4А: динамічний масив чисел + текстовий файл
#ifndef NUMBER_ARRAY_H
#define NUMBER_ARRAY_H
#include <string>
#include <ostream>
#include "FileOpenError.h"
#include "BadSizeError.h"

class NumberArray {
private:
    int* data_;
    int  size_;
public:
    explicit NumberArray(const int size);
    ~NumberArray();
    int  size() const { return size_; }
    int& at(const int i);                                        // доступ через покажчик
    long sum() const;
    void writeToFile(const std::string& path) const;      // запис масиву (перезапис)
    void appendSum(const std::string& path) const;        // дозапис суми
    static void printFile(const std::string& path, std::ostream& out);   // вивести вміст файлу
};
#endif
