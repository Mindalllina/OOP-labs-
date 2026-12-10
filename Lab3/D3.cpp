#include "D3.h"
D3::D3(int b, int d1, int d3) : D1(b, d1), d3_(d3) {}
void D3::show() const {
    D1::show();      // B доступний лише всередині D1 (private), тому друкує D1
    std::cout << "D3: d3 = " << d3_ << '\n';
}
std::ostream& operator<<(std::ostream& out, const D3& obj) {
    return out << "[D3 d1=" << obj.d1_ << " d3=" << obj.d3_ << "]";
}
