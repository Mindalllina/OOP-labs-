// main.cpp — ЛР5Б*: функтор і контейнер map
#include "Menu.h"
#ifdef _WIN32
#include <windows.h>
#endif
int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8); SetConsoleCP(CP_UTF8);
#endif
    Menu menu("staff.txt");
    menu.run();
    return 0;
}
