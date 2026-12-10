// Menu.cpp
#include "Menu.h"
#include "NotFoundError.h"
#include <iostream>
#include <fstream>
#include <limits>
using std::cout;

Menu::Menu(const std::string& dataFile) {
    std::ifstream in(dataFile);
    if (in) cout << "Завантажено з " << dataFile << ": " << staff_.insert(in) << " осіб\n";
    else cout << "Файл " << dataFile << " не знайдено\n";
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
        cout << "\n------ ЛР5Б*: Person, Staff, два map ------\n"
                "1. Усі поля, сортування по імені (operator<)\n"
                "2. Усі поля, сортування по віку (функтор)\n"
                "3. Лише прізвища\n4. Лише вік\n"
                "5. Вставити особу\n6. Видалити по прізвищу\n"
                "7. Пошук по прізвищу\n8. Пошук по віку\n0. Вихід\n";
        c = readInt("Ваш вибір: ");
        try {
            switch (c) {
            case 1: staff_.print(cout, Staff::Order::ByName); break;
            case 2: staff_.print(cout, Staff::Order::ByAge); break;
            case 3: staff_.printField(cout, Staff::Field::Name); break;
            case 4: staff_.printField(cout, Staff::Field::Age); break;
            case 5: { const std::string n = readWord("Прізвище: "); const int a = readInt("Вік: ");
                      const std::string p = readWord("Посада: ");
                      staff_.insert(Person(n, a), p); staff_.print(cout, Staff::Order::ByAge); break; }
            case 6: staff_.removeByName(readWord("Прізвище: ")); cout << "Видалено з обох контейнерів\n";
                    staff_.print(cout, Staff::Order::ByName); break;
            case 7: { Person p; std::string pos;
                      if (staff_.findByName(readWord("Прізвище: "), p, pos))
                          cout << "Знайдено: " << p.get_name() << ", " << p.get_age() << " р., " << pos << '\n';
                      else cout << "Не знайдено\n";
                      break; }
            case 8: { const int n = staff_.printByAge(cout, readInt("Вік: ")); cout << "Знайдено: " << n << '\n'; break; }
            }
        } catch (const NotFoundError& e) {
            cout << "Не знайдено: " << e.name() << '\n';
        }
    }
}
