// NumberArray.cpp
#include "NumberArray.h"
#include <fstream>

NumberArray::NumberArray(const int size) : data_(nullptr), size_(size) {
    if (size <= 0) throw BadSizeError(size);
    data_ = new int[size_];
}

NumberArray::~NumberArray() { delete[] data_; }

int& NumberArray::at(const int i) { return *(data_ + i); }

long NumberArray::sum() const {
    long s = 0;
    for (const int* p = data_; p < data_ + size_; ++p) s += *p;
    return s;
}

void NumberArray::writeToFile(const std::string& path) const {
    std::ofstream out(path);                  // режим за замовчуванням — перезапис
    if (!out) throw FileOpenError();
    out << "Масив:";
    for (const int* p = data_; p < data_ + size_; ++p) out << ' ' << *p;
    out << '\n';
}

void NumberArray::appendSum(const std::string& path) const {
    std::ofstream out(path, std::ios::app);   // app — дозапис у кінець
    if (!out) throw FileOpenError();
    out << "Сума: " << sum() << '\n';
}

void NumberArray::printFile(const std::string& path, std::ostream& out) {
    std::ifstream in(path);
    if (!in) throw FileOpenError();
    std::string line;
    while (std::getline(in, line)) out << "  " << line << '\n';
}
