#include "D1.h"
D1::D1(int b, int d1) : B(b), d1_(d1) {}
void D1::show() const {
    B::show();
    std::cout << "D1: d1 = " << d1_ << '\n';
}
std::ostream& operator<<(std::ostream& out, const D1& obj) {
    return out << "[D1 b=" << obj.b_ << " d1=" << obj.d1_ << "]";
}
