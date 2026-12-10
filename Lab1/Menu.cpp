// Menu.cpp
#include "Menu.h"
#include "AntelopeFile.h"
#include "AntelopeTable.h"
#include <iostream>
#include <limits>

static void clearInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

Menu::Menu(const std::string& dataFile)
    : defaultArr_(nullptr), paramArr_(nullptr), copyArr_(nullptr), count_(0), capacity_(0) {
    int records = AntelopeFile::countRecords(dataFile);
    if (records <= 0) {
        std::cout << "Файл " << dataFile << " не знайдено або порожній.\n";
        records = 0;
    }
    allocate(records + 10);                 // запас для нових записів
    count_ = AntelopeFile::load(dataFile, paramArr_, capacity_);
    buildCopies();
    std::cout << "Завантажено з файлу записів: " << count_ << '\n';
}

Menu::~Menu() { release(); }

void Menu::allocate(const int capacity) {
    capacity_   = capacity;
    defaultArr_ = new Antelope[capacity_];  // конструктор за умовчанням для кожного
    paramArr_   = new Antelope[capacity_];
    copyArr_    = new Antelope[capacity_];
}

void Menu::release() {
    delete[] defaultArr_;
    delete[] paramArr_;
    delete[] copyArr_;
    defaultArr_ = paramArr_ = copyArr_ = nullptr;
}

void Menu::buildCopies() {
    // масив 3 заповнюємо конструктором копіювання
    for (int i = 0; i < count_; ++i) {
        Antelope copy(*(paramArr_ + i));    // явний виклик конструктора копіювання
        *(copyArr_ + i) = copy;
    }
}

Antelope Menu::readFromKeyboard() {
    std::string name, habitat; char group; long population;
    std::cout << "Назва (одним словом): ";            std::cin >> name;
    std::cout << "Група (A/B/H): ";                   std::cin >> group;
    std::cout << "Житло (одним словом): ";            std::cin >> habitat;
    std::cout << "Чисельність популяції: ";
    while (!(std::cin >> population) || population < 0) {
        clearInput();
        std::cout << "Введіть невід'ємне число: ";
    }
    return Antelope(name, group, habitat, population);  // конструктор з параметрами
}

Antelope* Menu::chooseArray(int& number) {
    std::cout << "Який масив? 1 - за умовчанням, 2 - з параметрами, 3 - копії: ";
    std::cin >> number;
    switch (number) {
        case 1: return defaultArr_;
        case 2: return paramArr_;
        case 3: return copyArr_;
        default: clearInput(); return nullptr;
    }
}

void Menu::showAll() const {
    AntelopeTable::print(defaultArr_, count_, "Масив 1: конструктор за умовчанням");
    AntelopeTable::print(paramArr_,   count_, "Масив 2: конструктор з параметрами");
    AntelopeTable::print(copyArr_,    count_, "Масив 3: конструктор копіювання");
    AntelopeTable::printLegend();
}

void Menu::addFromKeyboard() {
    if (count_ >= capacity_) { std::cout << "Масив заповнений.\n"; return; }
    Antelope a = readFromKeyboard();
    *(paramArr_ + count_) = a;
    *(copyArr_ + count_)  = Antelope(a);    // копія
    ++count_;
    std::cout << "Додано.\n";
}

void Menu::editElement() {
    int arrNo = 0;
    Antelope* arr = chooseArray(arrNo);
    if (!arr || count_ == 0) { std::cout << "Немає що змінювати.\n"; return; }

    AntelopeTable::print(arr, count_, "Первинна таблиця");
    int idx;
    std::cout << "Номер запису (1.." << count_ << "): ";
    if (!(std::cin >> idx) || idx < 1 || idx > count_) { clearInput(); std::cout << "Невірний номер.\n"; return; }
    Antelope* item = arr + (idx - 1);

    std::cout << "Що змінити? 1 - назву, 2 - групу, 3 - житло, 4 - популяцію: ";
    int field; std::cin >> field;
    switch (field) {
        case 1: { std::string v; std::cout << "Нова назва: "; std::cin >> v; item->setName(v); break; }
        case 2: { char v; std::cout << "Нова група (A/B/H): "; std::cin >> v; item->setGroup(v); break; }
        case 3: { std::string v; std::cout << "Нове житло: "; std::cin >> v; item->setHabitat(v); break; }
        case 4: { long v; std::cout << "Нова популяція: "; std::cin >> v; item->setPopulation(v); break; }
        default: clearInput(); std::cout << "Невірний вибір.\n"; return;
    }
    AntelopeTable::print(arr, count_, "Таблиця після зміни");
}

void Menu::showOneWithGetters() {
    int arrNo = 0;
    Antelope* arr = chooseArray(arrNo);
    if (!arr) return;
    AntelopeTable::printWithGetters(arr, count_, "Масив " + std::to_string(arrNo));
}

void Menu::run() {
    int choice = -1;
    while (choice != 0) {
        std::cout << "\n------ МЕНЮ ------\n"
                  << "1. Показати всі три масиви (show)\n"
                  << "2. Додати антилопу з клавіатури\n"
                  << "3. Змінити параметр запису (set)\n"
                  << "4. Показати масив через get-функції\n"
                  << "0. Вихід\n"
                  << "Ваш вибір: ";
        if (!(std::cin >> choice)) { clearInput(); continue; }
        switch (choice) {
            case 1: showAll(); break;
            case 2: addFromKeyboard(); break;
            case 3: editElement(); break;
            case 4: showOneWithGetters(); break;
            case 0: std::cout << "До побачення!\n"; break;
            default: std::cout << "Немає такого пункту.\n";
        }
    }
}
