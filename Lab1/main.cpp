// main.cpp — ЛР1 "Класи", варіант 1 "Деякі види антилоп"
// Бублик Е.Ю., КН-1225а
#include "Menu.h"
#ifdef _WIN32
#include <windows.h>
#endif

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);   // українські літери в консолі
    SetConsoleCP(CP_UTF8);
#endif
    Menu menu("data.txt");
    menu.run();
    return 0;
}
