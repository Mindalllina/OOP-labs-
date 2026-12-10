// BinaryNumbers.cpp — усе робиться безпосередньо у файлі, одна змінна value
#include "BinaryNumbers.h"
#include <fstream>

BinaryNumbers::BinaryNumbers(const std::string& path) : path_(path) {}

void BinaryNumbers::create(const int first) const {
    std::ofstream out(path_, std::ios::binary | std::ios::trunc);
    if (!out) throw FileOpenError();
    for (int i = 0; i < COUNT; ++i) {
        int value = first + i;
        out.write(reinterpret_cast<const char*>(&value), sizeof(value));
    }
}

int BinaryNumbers::readAt(const int index) const {
    std::ifstream in(path_, std::ios::binary);
    if (!in) throw FileOpenError();
    in.seekg(static_cast<std::streamoff>(index) * sizeof(int));
    int value;
    if (!in.read(reinterpret_cast<char*>(&value), sizeof(value))) throw FileTooShortError();
    return value;
}

void BinaryNumbers::process() const {
    std::fstream f(path_, std::ios::binary | std::ios::in | std::ios::out);
    if (!f) throw FileOpenError();

    int value;                                                    // єдина змінна
    f.seekg(4 * sizeof(int));                                     // п'яте число (індекс 4)
    if (!f.read(reinterpret_cast<char*>(&value), sizeof(value))) throw FileTooShortError();

    if (value % 2 == 0) {                                         // парне — до нього 77
        value = 77;
        for (int i = 0; i < 4; ++i) {
            f.seekp(static_cast<std::streamoff>(i) * sizeof(int));
            f.write(reinterpret_cast<const char*>(&value), sizeof(value));
        }
    } else {                                                      // непарне — після нього 88
        value = 88;
        for (int i = 5; i < COUNT; ++i) {
            f.seekp(static_cast<std::streamoff>(i) * sizeof(int));
            f.write(reinterpret_cast<const char*>(&value), sizeof(value));
        }
    }
}

void BinaryNumbers::print(std::ostream& out) const {
    for (int i = 0; i < COUNT; ++i) out << readAt(i) << ' ';
    out << '\n';
}
