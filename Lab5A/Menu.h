// Menu.h — меню ЛР5А*
#ifndef MENU_H
#define MENU_H
#include "PhoneBook.h"
#include <string>

class Menu {
public:
    explicit Menu(const std::string& dataFile);
    void run();
private:
    std::string dataFile_;
    PhoneBook book_;
    static int readInt(const char* prompt);
    static std::string readWord(const char* prompt);
};
#endif
