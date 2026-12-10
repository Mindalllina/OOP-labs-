// Sobaka.h — ЛР3А: базовий клас
#ifndef SOBAKA_H
#define SOBAKA_H

class Sobaka {
protected:
    double weight_;   // вага, кг
    int    age_;      // вік, років
public:
    Sobaka();                 // конструктор без параметрів
    virtual ~Sobaka();
    void init(double weight, int age);
    void print() const;
    void golos() const;       // "ГАВ" якщо вага >= 10, інакше "гав"
};
#endif
