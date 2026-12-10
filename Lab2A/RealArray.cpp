// RealArray.cpp
#include "RealArray.h"

RealArray::RealArray(int size) : data_(new RealNumber[size]), size_(size) {}
RealArray::~RealArray() { delete[] data_; }

RealNumber& RealArray::operator[](int i)             { return *(data_ + i); }
const RealNumber& RealArray::operator[](int i) const { return *(data_ + i); }

RealNumber RealArray::max() const {
    RealNumber best = (*this)[0];
    for (int i = 1; i < size_; ++i) if ((*this)[i] > best) best = (*this)[i];   // > дружня
    return best;
}

RealNumber RealArray::min() const {
    RealNumber best = (*this)[0];
    for (int i = 1; i < size_; ++i) if ((*this)[i] < best) best = (*this)[i];   // < метод
    return best;
}

RealNumber RealArray::average() const {
    RealNumber sum(0);
    for (int i = 0; i < size_; ++i) sum = sum + (*this)[i];                     // + метод
    return sum / RealNumber(size_);
}
