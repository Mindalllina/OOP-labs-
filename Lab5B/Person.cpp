// Person.cpp
#include "Person.h"

Person::Person() : name_(""), age_(0) {}
Person::Person(const std::string& name) : name_(name), age_(0) {}
Person::Person(const int age) : name_(""), age_(age) {}
Person::Person(const std::string& name, const int age) : name_(name), age_(age) {}

bool Person::operator<(const Person& other) const {
    return name_ < other.name_;
}

// при однаковому віці порівнюємо ще й імена — інакше map вважав би людей одного віку
// однаковими ключами і зберіг би лише одного з них
bool Person::operator()(const Person& a, const Person& b) const {
    if (a.age_ != b.age_) return a.age_ < b.age_;
    return a.name_ < b.name_;
}
