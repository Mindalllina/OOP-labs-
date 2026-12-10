#include "Spaniel.h"
#include <iostream>
Spaniel::Spaniel() : color_("") { std::cout << "Конструктор SPANIEL\n"; }
Spaniel::~Spaniel() { std::cout << "Деструктор SPANIEL\n"; }
void Spaniel::initColor(const std::string& color) { color_ = color; }
void Spaniel::print() const { Sobaka::print(); std::cout << "Колір: " << color_ << '\n'; }
