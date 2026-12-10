// Menu.cpp
#include "Menu.h"
#include <fstream>
#include <limits>

Menu::Menu(const char* dataFile) : items_(nullptr), count_(0), capacity_(20) {
    items_ = new Antelope[capacity_];
    std::ifstream in(dataFile);
    while (count_ < capacity_ && in >> *(items_ + count_)) ++count_;   // читання через >>
    std::cout << "Завантажено з файлу: " << count_ << '\n';
}

Menu::~Menu() { delete[] items_; }

void Menu::printAll() const {
    for (int i = 0; i < count_; ++i)
        std::cout << i + 1 << ". " << *(items_ + i) << '\n';                // виведення через <<
}

Antelope& Menu::pick(const char* prompt) {
    printAll();
    int n = 0;
    std::cout << prompt << " (1.." << count_ << "): ";
    while (!(std::cin >> n) || n < 1 || n > count_) {
        std::cin.clear(); std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Ще раз: ";
    }
    return *(items_ + n - 1);
}

void Menu::run() {
    int c = -1;
    while (c != 0) {
        std::cout << "\n------ МЕНЮ (ЛР2) ------\n"
                  << "1. Показати всі (<<)\n"
                  << "2. Додати з клавіатури (>>)\n"
                  << "3. Порівняти два записи (== член класу)\n"
                  << "4. Порівняти популяцію з числом (== дружня)\n"
                  << "5. Скласти два записи (+ член класу)\n"
                  << "6. Додати особин до запису (+ дружня)\n"
                  << "7. Скопіювати один запис в інший (=)\n"
                  << "8. Довжина назви і житла ([])\n"
                  << "9. Переініціалізувати запис (())\n"
                  << "0. Вихід\nВаш вибір: ";
        if (!(std::cin >> c)) { std::cin.clear(); std::cin.ignore(1000, '\n'); continue; }
        switch (c) {
        case 1: printAll(); break;
        case 2:
            if (count_ == capacity_) { std::cout << "Немає місця\n"; break; }
            std::cout << "Введіть: Назва Група(A/B/H) Житло Популяція\n";
            std::cin >> *(items_ + count_); ++count_; break;
        case 3: {
            Antelope& a = pick("Перший"); Antelope& b = pick("Другий");
            std::cout << (a == b ? "Однакові\n" : "Різні\n"); break; }
        case 4: {
            Antelope& a = pick("Запис"); long p; std::cout << "Число: "; std::cin >> p;
            std::cout << (a == p ? "Популяція дорівнює числу\n" : "Не дорівнює\n"); break; }
        case 5: {
            Antelope& a = pick("Перший"); Antelope& b = pick("Другий");
            std::cout << "Результат a + b: " << (a + b) << '\n'; break; }
        case 6: {
            Antelope& a = pick("Запис"); long p; std::cout << "Скільки додати: "; std::cin >> p;
            a = a + p; std::cout << "Тепер: " << a << '\n'; break; }
        case 7: {
            Antelope& from = pick("Звідки копіювати"); Antelope& to = pick("Куди");
            to = from; printAll(); break; }
        case 8: {
            Antelope& a = pick("Запис");
            std::cout << "Довжина назви: " << a[0] << ", житла: " << a[1] << '\n'; break; }
        case 9: {
            Antelope& a = pick("Запис");
            std::string n, h; char g; long p;
            std::cout << "Назва Група Житло Популяція: "; std::cin >> n >> g >> h >> p;
            a(n, g, h, p); std::cout << "Тепер: " << a << '\n'; break; }
        case 0: break;
        default: std::cout << "Немає такого пункту\n";
        }
    }
}
