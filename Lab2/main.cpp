// main.cpp — ЛР2 "Перевантаження", варіант 1 (антилопи)
#include "Menu.h"
#ifdef _WIN32
#include <windows.h>
#endif
int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8); SetConsoleCP(CP_UTF8);
#endif
    Menu menu("data.txt");
    menu.run();
    return 0;
}
