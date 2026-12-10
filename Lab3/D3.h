// D3.h — D3 : protected D1
#ifndef D3_H
#define D3_H
#include "D1.h"

class D3 : protected D1 {
protected:
    int d3_;
public:
    D3(int b, int d1, int d3);
    void show() const override;
    friend std::ostream& operator<<(std::ostream& out, const D3& obj);
};
#endif
