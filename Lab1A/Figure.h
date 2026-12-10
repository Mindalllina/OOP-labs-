// Figure.h — ЛР1А: площа круга або трикутника
#ifndef FIGURE_H
#define FIGURE_H

class Figure {
private:
    double a_;   // радіус (круг) або висота (трикутник)
    double b_;   // основа трикутника; 0 означає круг

public:
    // аргумент за умовчанням: якщо b не передали — це круг
    Figure(double a, double b = 0);

    bool   isCircle() const;
    double area() const;
    void   show() const;
};

#endif
