// main.cpp — ЛР3А: наслідування без передачі параметрів у конструктор
#include "Spaniel.h"
#include "Dog.h"
#include <iostream>
#ifdef _WIN32
#include <windows.h>
#endif

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    std::cout << "--- створюємо спанієля ---\n";
    Spaniel s;
    s.init(8.5, 3);
    s.initColor("рудий");
    s.print();
    s.golos();

    std::cout << "\n--- створюємо собаку ---\n";
    Dog d;
    d.init(32, 5);
    d.initHeight(65);
    d.print();
    d.golos();

    std::cout << "\n--- кінець main: деструктори у зворотному порядку ---\n";
    return 0;
}
