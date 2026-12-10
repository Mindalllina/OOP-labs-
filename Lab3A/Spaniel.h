// Spaniel.h — похідний від Sobaka
#ifndef SPANIEL_H
#define SPANIEL_H
#include "Sobaka.h"
#include <string>

class Spaniel : public Sobaka {
private:
    std::string color_;
public:
    Spaniel();
    ~Spaniel();
    void initColor(const std::string& color);
    void print() const;
};
#endif
