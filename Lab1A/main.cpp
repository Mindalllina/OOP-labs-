// main.cpp — ЛР1А
#include "Figure.h"
#include <iostream>
#ifdef _WIN32
#include <windows.h>
#endif

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    Figure kr(10);       // круг: тільки радіус
    Figure tr(10, 20);   // трикутник: висота і основа
    kr.show();
    tr.show();

    double a, b;
    std::cout << "\nВведіть радіус круга: ";
    std::cin >> a;
    Figure userCircle(a);
    userCircle.show();

    std::cout << "Введіть висоту і основу трикутника: ";
    std::cin >> a >> b;
    Figure userTriangle(a, b);
    userTriangle.show();
    return 0;
}
