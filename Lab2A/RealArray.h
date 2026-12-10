// RealArray.h — масив об'єктів RealNumber з оператором []
#ifndef REAL_ARRAY_H
#define REAL_ARRAY_H
#include "RealNumber.h"

class RealArray {
private:
    RealNumber* data_;
    int size_;
public:
    explicit RealArray(int size);
    ~RealArray();
    int size() const { return size_; }
    RealNumber& operator[](int i);               // доступ до елемента
    const RealNumber& operator[](int i) const;
    RealNumber max() const;
    RealNumber min() const;
    RealNumber average() const;
};
#endif
