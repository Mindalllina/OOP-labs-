// Menu.h — меню для демонстрації операторів
#ifndef MENU_H
#define MENU_H
#include "Antelope.h"

class Menu {
private:
    Antelope* items_;
    int count_;
    int capacity_;
    Antelope& pick(const char* prompt);
    void printAll() const;
public:
    explicit Menu(const char* dataFile);
    ~Menu();
    void run();
};
#endif
