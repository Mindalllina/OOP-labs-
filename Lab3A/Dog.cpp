#include "Dog.h"
#include <iostream>
Dog::Dog() : height_(0) { std::cout << "Конструктор DOG\n"; }
Dog::~Dog() { std::cout << "Деструктор DOG\n"; }
void Dog::initHeight(int height) { height_ = height; }
void Dog::print() const { Sobaka::print(); std::cout << "Зріст: " << height_ << " см\n"; }
