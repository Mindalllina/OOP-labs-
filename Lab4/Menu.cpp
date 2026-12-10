// Menu.cpp — візуалізація: усі повідомлення для користувача тут
#include "Menu.h"
#include "FileOpenError.h"
#include "FileReadError.h"
#include "RecordIndexError.h"
#include <fstream>
#include <limits>

Menu::Menu(const char* textData, const char* binaryFile)
    : items_(nullptr), count_(0), capacity_(20), file_(binaryFile) {
    items_ = new Antelope[capacity_];
    std::ifstream in(textData);
    while (count_ < capacity_ && in >> *(items_ + count_)) ++count_;   // початкові дані з текстового файлу
    std::cout << "Початкових записів (з " << textData << "): " << count_ << '\n';
}

Menu::~Menu() { delete[] items_; }

void Menu::printAll() const {
    if (count_ == 0) { std::cout << "Масив порожній\n"; return; }
    for (int i = 0; i < count_; ++i)
        std::cout << i + 1 << ". " << *(items_ + i) << '\n';
}

int Menu::readNumber(const char* prompt) const {
    int n;
    std::cout << prompt;
    while (!(std::cin >> n)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Введіть число: ";
    }
    return n;
}

void Menu::saveOne() {
    printAll();
    int n = readNumber("Номер об'єкта для збереження: ");
    if (n < 1 || n > count_) throw RecordIndexError(n, count_);
    file_.appendOne(*(items_ + n - 1));
    std::cout << "Збережено. Записів у файлі: " << file_.count() << '\n';
}

void Menu::showOneFromFile() {
    std::cout << "Записів у файлі: " << file_.count() << '\n';
    int n = readNumber("Номер запису у файлі: ");
    Antelope a = file_.readOne(n);
    std::cout << "Запис " << n << ": " << a << '\n';
}

void Menu::saveAll() {
    file_.saveAll(items_, count_);
    std::cout << "Збережено весь масив: " << count_ << " записів\n";
}

void Menu::loadAll() {
    count_ = file_.readAll(items_, capacity_);
    std::cout << "Прочитано з файлу: " << count_ << " записів\n";
    printAll();
}

void Menu::run() {
    int c = -1;
    while (c != 0) {
        std::cout << "\n------ МЕНЮ (ЛР4, бінарний файл) ------\n"
                  << "1. Показати масив\n"
                  << "2. Зберегти один об'єкт у файл\n"
                  << "3. Показати один об'єкт з файлу\n"
                  << "4. Зберегти весь масив у файл\n"
                  << "5. Прочитати весь масив з файлу\n"
                  << "0. Вихід\n";
        c = readNumber("Ваш вибір: ");
        try {                                   // обробка виняткових ситуацій
            switch (c) {
                case 1: printAll(); break;
                case 2: saveOne(); break;
                case 3: showOneFromFile(); break;
                case 4: saveAll(); break;
                case 5: loadAll(); break;
                case 0: break;
                default: std::cout << "Немає такого пункту\n";
            }
        }
        catch (const RecordIndexError& e) {
            std::cout << "Помилка: номер " << e.index() << " неправильний, допустимо 1.." << e.count() << '\n';
        }
        catch (const FileOpenError& e) {
            std::cout << "Помилка: не вдалося відкрити файл для " << (e.forWriting() ? "запису" : "читання") << '\n';
        }
        catch (const FileReadError&) {
            std::cout << "Помилка: файл пошкоджений\n";
        }
    }
}
