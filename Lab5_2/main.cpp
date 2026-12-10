// main.cpp — ЛР5.2, варіант 1 (vector, list, map)
// Тестові дані читаються з файлу data.txt:
//   рядок 1 — кількість чисел n, рядок 2 — n чисел, далі пари "ім'я оцінка"
#include "Containers.h"
#include <iostream>
#include <fstream>
#ifdef _WIN32
#include <windows.h>
#endif
using std::cout;

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    std::ifstream in("data.txt");
    if (!in) { cout << "Не вдалося відкрити data.txt\n"; return 1; }

    int n = 0;
    in >> n;
    std::vector<int> v;
    std::list<int> l;
    for (int i = 0; i < n; ++i) { int x; in >> x; v.push_back(x); l.push_back(x); }

    std::map<std::string, int> grades;
    std::string name;
    int grade;
    while (in >> name >> grade) grades[name] = grade;

    // 1. vector — сума
    cout << "1) Вектор: ";
    for (int x : v) cout << x << ' ';
    cout << "\n   Сума елементів: " << Containers::vectorSum(v) << "\n\n";

    // 2. list — видалення від'ємних
    cout << "2) Список до:    ";
    for (int x : l) cout << x << ' ';
    Containers::removeNegatives(l);
    cout << "\n   Список після: ";
    for (int x : l) cout << x << ' ';
    cout << "\n\n";

    // 3. map — студент з найнижчою оцінкою
    cout << "3) Студенти та оцінки:\n";
    for (const auto& p : grades) cout << "   " << p.first << ": " << p.second << '\n';
    try {
        auto it = Containers::minGrade(grades);
        cout << "   Найнижча оцінка: " << it->first << " — " << it->second << '\n';
    }
    catch (const EmptyContainerError&) {
        cout << "   Словник порожній\n";
    }
    return 0;
}
