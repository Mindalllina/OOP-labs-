// D1.h — D1 : private B
#ifndef D1_H
#define D1_H
#include "B.h"

class D1 : private B {
protected:
    int d1_;
public:
    D1(int b, int d1);
    void show() const override;
    friend std::ostream& operator<<(std::ostream& out, const D1& obj);
};
#endif
