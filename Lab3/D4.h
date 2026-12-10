// D4.h — D4 : public D1, protected B, protected D2 (множинне наслідування)
// B у D2 і пряма база B — віртуальні, тому це одна спільна копія.
// D1 наслідує B приватно (не віртуально), тож у D4 є ще одна, закрита копія B.
// Компілятор попереджає, що пряма база B "недоступна через неоднозначність" —
// до неї звертаємося явно через D2::b_.
#ifndef D4_H
#define D4_H
#include "D1.h"
#include "D2.h"

class D4 : public D1, protected virtual B, protected D2 {
protected:
    int d4_;
public:
    D4(int b, int d1, int d2, int d4);
    void show() const override;
    friend std::ostream& operator<<(std::ostream& out, const D4& obj);
};
#endif
