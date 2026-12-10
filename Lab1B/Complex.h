// Complex.h — ЛР1Б: комплексне число r + mi
#ifndef COMPLEX_H
#define COMPLEX_H

class Complex {
private:
    double r_;   // дійсна частина
    double m_;   // уявна частина

public:
    Complex();                         // 0 + 0i
    Complex(double r, double m);

    void   init(const double r, const double m);   // ініціалізація r та m
    void   addToReal(const int value);            // додати ціле до r
    void   addToImag(const int value);            // додати ціле до m
    Complex add(const Complex& other) const;      // скласти два числа
    void   show() const;                          // вивести r + mi
};

#endif
