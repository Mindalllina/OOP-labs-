// Menu.cpp
#include "Menu.h"
#include "FileOpenError.h"
#include "NotFoundError.h"
#include "BadMarkError.h"
#include <iostream>
#include <fstream>
#include <limits>
using std::cout;

Menu::Menu(const std::string& testData, const std::string& binaryFile)
    : testData_(testData), file_(binaryFile) {}

int Menu::readInt(const char* prompt) {
    int v; cout << prompt;
    while (!(std::cin >> v)) {
        if (std::cin.eof()) return 0;
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        cout << "Введіть ціле число: ";
    }
    return v;
}

float Menu::readFloat(const char* prompt) {
    float v; cout << prompt;
    while (!(std::cin >> v)) {
        if (std::cin.eof()) return 0.0f;
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        cout << "Введіть число: ";
    }
    return v;
}

std::string Menu::readWord(const char* prompt) {
    std::string s; cout << prompt; std::cin >> s; return s;
}

void Menu::createFromKeyboard() {
    const int n = readInt("Скільки студентів записати: ");
    file_.create();
    for (int i = 0; i < n; ++i) {
        cout << "Студент " << i + 1 << " (прізвище_ініціали група бал): ";
        Student s;
        if (s.input(std::cin)) file_.append(s);
    }
    cout << "Створено файл, записів: " << file_.count() << '\n';
}

void Menu::createFromTestFile() {
    std::ifstream in(testData_);
    if (!in) throw FileOpenError(false);
    file_.create();
    Student s;
    while (s.input(in)) file_.append(s);
    cout << "Файл створено з " << testData_ << ", записів: " << file_.count() << '\n';
}

void Menu::addStudent() {
    cout << "Новий студент (прізвище_ініціали група бал): ";
    Student s;
    if (s.input(std::cin)) file_.append(s);
    cout << "Додано в кінець файлу. Записів: " << file_.count() << '\n';
}

void Menu::updateMark() {
    const std::string name = readWord("Прізвище: ");
    const float mark = readFloat("Новий бал: ");
    file_.updateMark(name, mark);
    cout << "Оцінку оновлено прямо у файлі\n";
}

void Menu::removeStudent() {
    const std::string name = readWord("Прізвище для видалення: ");
    file_.remove(name);
    cout << "Видалено. Записів: " << file_.count() << '\n';
}

void Menu::search() {
    const int c = readInt("Пошук: 1 — бал вище заданого, 2 — за групою: ");
    int found = 0;
    if (c == 1) found = file_.printByMinMark(cout, readFloat("Бал вище: "));
    else if (c == 2) found = file_.printByGroup(cout, readInt("Група: "));
    cout << "Знайдено: " << found << '\n';
}

void Menu::run() {
    int c = -1;
    while (c != 0) {
        cout << "\n------ ЛР4В*: бінарний файл STUDENTS.dat ------\n"
                "1. Створити файл: ввести N студентів з клавіатури\n"
                "2. Створити файл з тестових даних (" << testData_ << ")\n"
                "3. Вивести список студентів\n"
                "4. Оновити оцінку студента\n"
                "5. Додати студента в кінець файлу\n"
                "6. Видалити студента за прізвищем\n"
                "7. Пошук за критерієм\n"
                "0. Вихід\n";
        c = readInt("Ваш вибір: ");
        try {
            switch (c) {
            case 1: createFromKeyboard(); break;
            case 2: createFromTestFile(); break;
            case 3: file_.printAll(cout); break;
            case 4: updateMark(); break;
            case 5: addStudent(); break;
            case 6: removeStudent(); break;
            case 7: search(); break;
            }
        } catch (const FileOpenError& e) {
            cout << "Помилка: файл не вдалося відкрити для " << (e.forWriting() ? "запису" : "читання")
                 << " (спочатку створіть файл — пункт 1 або 2)\n";
        } catch (const NotFoundError& e) {
            cout << "Помилка: студента \"" << e.name() << "\" у файлі немає\n";
        } catch (const BadMarkError& e) {
            cout << "Помилка: бал " << e.mark() << " поза межами 0..5\n";
        }
    }
}
