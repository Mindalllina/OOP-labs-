#include "D2.h"
D2::D2(int b, int d2) : B(b), d2_(d2) {}
void D2::show() const {
    B::show();
    std::cout << "D2: d2 = " << d2_ << '\n';
}
std::ostream& operator<<(std::ostream& out, const D2& obj) {
    return out << "[D2 b=" << obj.b_ << " d2=" << obj.d2_ << "]";
}
