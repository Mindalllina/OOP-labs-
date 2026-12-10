// main.cpp — ЛР5.1
#include "Number.h"
#ifdef _WIN32
#include <windows.h>
#endif
using std::cout;

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    Number<int> i0;                 // за умовчанням
    Number<int> i1(7), i2(5);       // з параметром
    Number<double> d1(2.5), d2(0.75);

    cout << "i0 = "; i0.print(cout); cout << '\n';
    cout << "i1 = "; i1.print(cout); cout << ", i2 = "; i2.print(cout); cout << '\n';
    cout << "d1 = "; d1.print(cout); cout << ", d2 = "; d2.print(cout); cout << '\n';

    Number<int> si = i1 + i2;       // int + int
    cout << "i1 + i2 = "; si.print(cout); cout << '\n';
    Number<double> sd = d1 + d2;    // double + double
    cout << "d1 + d2 = "; sd.print(cout); cout << '\n';
    Number<double> mix = d1 + i1;   // double + int (різні типи)
    cout << "d1 + i1 = "; mix.print(cout); cout << '\n';

    i0 = i1;                        // присвоєння
    cout << "після i0 = i1: i0 = "; i0.print(cout); cout << '\n';
    return 0;
}
