#include "D4.h"
D4::D4(int b, int d1, int d2, int d4) : B(b), D1(b, d1), D2(b, d2), d4_(d4) {}
void D4::show() const {
    D1::show();                                      // B всередині D1 + d1
    std::cout << "B (спільна з D2): b = " << D2::b_ << '\n';
    std::cout << "D2: d2 = " << d2_ << '\n';
    std::cout << "D4: d4 = " << d4_ << '\n';
}
std::ostream& operator<<(std::ostream& out, const D4& obj) {
    return out << "[D4 b=" << obj.D2::b_ << " d1=" << obj.d1_
               << " d2=" << obj.d2_ << " d4=" << obj.d4_ << "]";
}
