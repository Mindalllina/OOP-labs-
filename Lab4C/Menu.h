// Menu.h — меню ЛР4В*: усі повідомлення для користувача тут
#ifndef MENU_H
#define MENU_H
#include "StudentFile.h"
#include <string>

class Menu {
public:
    Menu(const std::string& testData, const std::string& binaryFile);
    void run();
private:
    std::string testData_;
    StudentFile file_;
    void createFromKeyboard();
    void createFromTestFile();
    void addStudent();
    void updateMark();
    void removeStudent();
    void search();
    static int    readInt(const char* prompt);
    static float  readFloat(const char* prompt);
    static std::string readWord(const char* prompt);
};
#endif
