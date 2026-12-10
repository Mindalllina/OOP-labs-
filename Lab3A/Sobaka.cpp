#include "Sobaka.h"
#include <iostream>
Sobaka::Sobaka() : weight_(0), age_(0) { std::cout << "Конструктор SOBAKA\n"; }
Sobaka::~Sobaka() { std::cout << "Деструктор SOBAKA\n"; }
void Sobaka::init(double weight, int age) { weight_ = weight; age_ = age; }
void Sobaka::print() const { std::cout << "Вага: " << weight_ << " кг, вік: " << age_ << " р.\n"; }
void Sobaka::golos() const { std::cout << (weight_ >= 10 ? "ГАВ" : "гав") << '\n'; }
