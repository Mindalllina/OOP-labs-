// Number.h — значення телефонної книжки (second): номер телефону
#ifndef NUMBER_H
#define NUMBER_H
#include <string>

class Number {
public:
    Number() {}
    explicit Number(const std::string& phone) : phone_(phone) {}
    std::string get() const { return phone_; }   // функція виведення
private:
    std::string phone_;
};
#endif
