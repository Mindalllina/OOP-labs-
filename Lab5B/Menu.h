// Menu.h — меню ЛР5Б*
#ifndef MENU_H
#define MENU_H
#include "Staff.h"
#include <string>

class Menu {
public:
    explicit Menu(const std::string& dataFile);
    void run();
private:
    Staff staff_;
    static int readInt(const char* prompt);
    static std::string readWord(const char* prompt);
};
#endif
