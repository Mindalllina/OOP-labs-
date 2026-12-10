// Number.h — ЛР5.1: шаблонний клас для цілих і дійсних чисел
#ifndef NUMBER_H
#define NUMBER_H
#include <iostream>

template <typename T>
class Number {
private:
    T value_;                                    // одна змінна узагальненого типу
public:
    Number() : value_(T()) {}                    // конструктор за умовчанням (0)
    explicit Number(T value) : value_(value) {}  // конструктор з параметром

    T get() const { return value_; }
    void print(std::ostream& out) const { out << value_; }   // функція друку

    Number& operator=(const Number& other) {     // присвоєння
        if (this != &other) value_ = other.value_;
        return *this;
    }

    // складання "різних чисел": Number<T> + Number<U>, напр. int + double
    template <typename U>
    Number operator+(const Number<U>& other) const {
        return Number(static_cast<T>(value_ + other.get()));
    }
};

// Шаблон повністю у .h — компілятор має бачити реалізацію, щоб створити Number<int>, Number<double>
#endif
