// Dog.h — похідний від Sobaka
#ifndef DOG_H
#define DOG_H
#include "Sobaka.h"

class Dog : public Sobaka {
private:
    int height_;   // зріст, см
public:
    Dog();
    ~Dog();
    void initHeight(int height);
    void print() const;
};
#endif
