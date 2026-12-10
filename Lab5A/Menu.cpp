// Menu.cpp
#include "Menu.h"
#include "NotFoundError.h"
#include <iostream>
#include <fstream>
#include <limits>
using std::cout;

Menu::Menu(const std::string& dataFile) : dataFile_(dataFile) {
    std::ifstream in(dataFile_);
    if (in) cout << "Завантажено з " << dataFile_ << ": " << book_.load(in) << " записів\n";
    else cout << "Файл " << dataFile_ << " не знайдено, книжка порожня\n";
}

int Menu::readInt(const char* prompt) {
    int v; cout << prompt;
    while (!(std::cin >> v)) {
        if (std::cin.eof()) return 0;
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        cout << "Введіть число: ";
    }
    return v;
}

std::string Menu::readWord(const char* prompt) {
    std::string s; cout << prompt; std::cin >> s; return s;
}

void Menu::run() {
    int c = -1;
    while (c != 0) {
        cout << "\n------ ЛР5А*: телефонна книжка map<Name, Number> ------\n"
                "1. Надрукувати весь список\n2. Пошук по імені (ключу)\n"
                "3. Усі, у кого прізвище на певну букву\n4. Видалити всіх на певну букву\n"
                "5. Додати запис\n0. Вихід\n";
        c = readInt("Ваш вибір: ");
        try {
            switch (c) {
            case 1: book_.printAll(cout); break;
            case 2: { const std::string s = readWord("Прізвище: "); const std::string f = readWord("Ім'я: ");
                      const Number& num = book_.find(Name(s, f));   // спочатку шукаємо, потім друкуємо
                      cout << "Номер: " << num.get() << '\n'; break; }
            case 3: { const int n = book_.printByLetter(cout, readWord("Буква: ")); cout << "Знайдено: " << n << '\n'; break; }
            case 4: { const int n = book_.removeByLetter(readWord("Буква: ")); cout << "Видалено: " << n << '\n';
                      book_.printAll(cout); break; }
            case 5: { const std::string s = readWord("Прізвище: "); const std::string f = readWord("Ім'я: ");
                      book_.add(Name(s, f), Number(readWord("Номер: "))); book_.printAll(cout); break; }
            }
        } catch (const NotFoundError& e) {
            cout << "Не знайдено: " << e.name().get() << '\n';
        }
    }
}
