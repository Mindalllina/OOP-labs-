// main.cpp — ЛР2В
#include "Date.h"
#ifdef _WIN32
#include <windows.h>
#endif
using std::cout;

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    int d, m, y;
    cout << "Перша дата (день місяць рік): ";  std::cin >> d >> m >> y;
    Date a(d, m, y);
    cout << "Друга дата (день місяць рік): ";  std::cin >> d >> m >> y;
    Date b(d, m, y);

    cout << "Між " << a << " і " << b << ": " << (b - a) << " днів\n";
    cout << a << (a < b ? " передує " : " не передує ") << b << '\n';

    Date c(31, 12, 2024);
    cout << "\nПеревірка ++: " << c << " -> ";
    ++c;
    cout << c << '\n';
    Date f(28, 2, 2024);
    cout << f << " -> " << ++f << " -> " << ++f << "  (2024 високосний)\n";
    return 0;
}
