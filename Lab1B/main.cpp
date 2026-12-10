// main.cpp — ЛР1Б
#include "Complex.h"
#include <iostream>
#ifdef _WIN32
#include <windows.h>
#endif

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    Complex a;
    a.init(5, 4);
    std::cout << "a = "; a.show();

    a.addToReal(2);
    a.addToImag(-1);
    std::cout << "a після +2 до r і -1 до m: "; a.show();

    double r, m;
    std::cout << "Введіть r і m другого числа: ";
    std::cin >> r >> m;
    Complex b(r, m);
    std::cout << "b = "; b.show();

    Complex sum = a.add(b);
    std::cout << "a + b = "; sum.show();
    return 0;
}
