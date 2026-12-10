// main.cpp — ЛР2А: тест усіх операторів RealNumber
#include "RealArray.h"
#ifdef _WIN32
#include <windows.h>
#endif
using std::cout;

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    RealNumber a, b;
    cout << "Введіть два числа a і b: ";
    std::cin >> a >> b;                                   // >>
    cout << "a = " << a << ", b = " << b << '\n';         // <<

    cout << std::boolalpha;
    cout << "a == b: " << (a == b) << "   a != b: " << (a != b) << '\n';
    cout << "a <  b: " << (a <  b) << "   a >  b: " << (a >  b) << '\n';
    cout << "a <= b: " << (a <= b) << "   a >= b: " << (a >= b) << '\n';

    cout << "a + b = " << (a + b) << ", a - b = " << (a - b)
         << ", a * b = " << (a * b) << ", a / b = " << (a / b) << '\n';

    RealNumber c = a;                                     // конструктор копіювання
    cout << "c = a: " << c << '\n';
    cout << "c++ повертає " << c++ << ", тепер c = " << c << '\n';
    cout << "++c повертає " << ++c << '\n';
    cout << "c-- повертає " << c-- << ", тепер c = " << c << '\n';
    cout << "--c повертає " << --c << '\n';
    c = b;                                                // =
    cout << "c = b: " << c << '\n';

    int n;
    cout << "\nСкільки чисел у масиві? ";
    std::cin >> n;
    if (n < 1) n = 1;
    {
        RealArray arr(n);
        for (int i = 0; i < n; ++i) { cout << "arr[" << i << "] = "; std::cin >> arr[i]; }
        cout << "Максимум: " << arr.max() << ", мінімум: " << arr.min()
             << ", середнє: " << arr.average() << '\n';
        cout << "Зараз існує об'єктів RealNumber: " << RealNumber::getCount() << '\n';
    }
    cout << "Після видалення масиву: " << RealNumber::getCount() << '\n';
    return 0;
}
