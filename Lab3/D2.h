// D2.h — D2 : public B
#ifndef D2_H
#define D2_H
#include "B.h"

class D2 : public virtual B {
protected:
    int d2_;
public:
    D2(int b, int d2);
    void show() const override;
    friend std::ostream& operator<<(std::ostream& out, const D2& obj);
};
#endif
