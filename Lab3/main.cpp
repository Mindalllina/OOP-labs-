// main.cpp — ЛР3, варіант 1
// Схема: D1 : private B;  D2 : public B;  D3 : protected D1;
//        D4 : public D1, protected B, protected D2
#include "D3.h"
#include "D4.h"
#ifdef _WIN32
#include <windows.h>
#endif
using std::cout;

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    B  b(1);
    D1 d1(10, 11);
    D2 d2(20, 22);
    D3 d3(30, 31, 33);
    D4 d4(40, 41, 42, 44);

    cout << "=== show() кожного об'єкта ===\n";
    cout << "-- B --\n";  b.show();
    cout << "-- D1 --\n"; d1.show();
    cout << "-- D2 --\n"; d2.show();
    cout << "-- D3 --\n"; d3.show();
    cout << "-- D4 --\n"; d4.show();

    cout << "\n=== оператор << ===\n";
    cout << b << '\n' << d1 << '\n' << d2 << '\n' << d3 << '\n' << d4 << '\n';

    cout << "\n=== віртуальна функція через покажчик на базу ===\n";
    B* pb = &d2;       // можна: D2 наслідує B публічно
    pb->show();        // викликається D2::show()
    D1* pd1 = &d4;     // можна: D4 наслідує D1 публічно
    pd1->show();       // викликається D4::show()

    // B* bad1 = &d1;   // помилка: D1 наслідує B приватно
    // D1* bad2 = &d3;  // помилка: D3 наслідує D1 захищено
    // B* bad3 = &d4;   // помилка: у D4 шлях до B через D1 private, а напряму — protected
    cout << "\nПеретворення D1->B, D3->D1, D4->B заборонені (private/protected наслідування).\n";
    cout << "У D4 дві підоб'єкти B: приватна всередині D1 і спільна віртуальна (пряма protected + через D2).\n";
    return 0;
}
