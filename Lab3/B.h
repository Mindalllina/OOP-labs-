// B.h — базовий клас ієрархії (ЛР3, варіант 1)
#ifndef B_H
#define B_H
#include <iostream>

class B {
protected:
    int b_;
public:
    explicit B(int b);
    virtual ~B() {}
    virtual void show() const;
    friend std::ostream& operator<<(std::ostream& out, const B& obj);
};
#endif
