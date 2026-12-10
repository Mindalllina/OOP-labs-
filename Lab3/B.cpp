#include "B.h"
B::B(int b) : b_(b) {}
void B::show() const { std::cout << "B: b = " << b_ << '\n'; }
std::ostream& operator<<(std::ostream& out, const B& obj) { return out << "[B b=" << obj.b_ << "]"; }
