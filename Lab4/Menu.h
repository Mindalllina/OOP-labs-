// Menu.h — меню ЛР4
#ifndef MENU_H
#define MENU_H
#include "Antelope.h"
#include "AntelopeBinaryFile.h"

class Menu {
private:
    Antelope* items_;
    int count_;
    int capacity_;
    AntelopeBinaryFile file_;

    void printAll() const;
    int  readNumber(const char* prompt) const;
    void saveOne();
    void showOneFromFile();
    void saveAll();
    void loadAll();
public:
    Menu(const char* textData, const char* binaryFile);
    ~Menu();
    void run();
};
#endif
