// Menu.h — меню програми; зберігає три масиви об'єктів
#ifndef MENU_H
#define MENU_H

#include "Antelope.h"
#include <string>

class Menu {
private:
    Antelope* defaultArr_;  // масив 1: конструктор за умовчанням
    Antelope* paramArr_;    // масив 2: конструктор з параметрами (файл / клавіатура)
    Antelope* copyArr_;     // масив 3: конструктор копіювання
    int count_;
    int capacity_;

    void allocate(const int capacity);
    void release();
    void buildCopies();
    Antelope* chooseArray(int& number);
    static Antelope readFromKeyboard();

    void showAll() const;
    void addFromKeyboard();
    void editElement();
    void showOneWithGetters();

public:
    explicit Menu(const std::string& dataFile);
    ~Menu();
    void run();
};

#endif
