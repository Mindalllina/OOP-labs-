// main.cpp — ЛР4Б
#include "BinaryNumbers.h"
#include <iostream>
#ifdef _WIN32
#include <windows.h>
#endif

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    BinaryNumbers f("numbers.dat");
    try {
        int first;
        std::cout << "З якого числа почати (будуть записані 10 чисел підряд)? ";
        std::cin >> first;
        f.create(first);
        std::cout << "Файл до обробки:    "; f.print(std::cout);
        std::cout << "П'яте число: " << f.readAt(4)
                  << (f.readAt(4) % 2 == 0 ? " — парне, замінюю всі до нього на 77\n"
                                           : " — непарне, замінюю всі після нього на 88\n");
        f.process();
        std::cout << "Файл після обробки: "; f.print(std::cout);
    }
    catch (const FileOpenError&)     { std::cout << "Помилка: не вдалося відкрити numbers.dat\n"; }
    catch (const FileTooShortError&) { std::cout << "Помилка: у файлі менше 10 чисел\n"; }
    return 0;
}
