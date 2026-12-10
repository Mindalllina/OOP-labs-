// main.cpp — ЛР4В* "Бінарні файли": клас Student і файл STUDENTS.dat
#include "Menu.h"
#ifdef _WIN32
#include <windows.h>
#endif
int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8); SetConsoleCP(CP_UTF8);
#endif
    Menu menu("students.txt", "STUDENTS.dat");
    menu.run();
    return 0;
}
