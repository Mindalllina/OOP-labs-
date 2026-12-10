// main.cpp — ЛР2Б
#include "System.h"
#include <iostream>
#ifdef _WIN32
#include <windows.h>
#endif
using std::cout;

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    cout << std::boolalpha;
    System s1(true, true, false);
    System s2(false, false, true);
    System s3(false, false, false);
    s1.show("s1"); s2.show("s2"); s3.show("s3");

    cout << "\ns1 && s2 = " << (s1 && s2) << "  (c1,c2 у s1 true, c3 у s2 true)\n";
    cout << "s1 && s3 = " << (s1 && s3) << "  (c3 у s3 false)\n";
    cout << "s2 || s3 = " << (s2 || s3) << "\n";
    cout << "s3 || s3 = " << (s3 || s3) << "  (всі false)\n";

    !s3;
    cout << "\nПісля !s3: "; s3.show("s3");
    cout << "s1 && s3 = " << (s1 && s3) << '\n';
    return 0;
}
