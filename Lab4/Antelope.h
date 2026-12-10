// Antelope.h — ЛР2: клас з ЛР1 + перевантаження операторів
#ifndef ANTELOPE_H
#define ANTELOPE_H

#include <string>
#include <iostream>

class Antelope {
private:
    std::string name_;
    char        group_;
    std::string habitat_;
    long        population_;

public:
    Antelope();
    Antelope(const std::string& name, char group, const std::string& habitat, long population);
    Antelope(const Antelope& other);

    std::string getName() const       { return name_; }
    char        getGroup() const      { return group_; }
    std::string getHabitat() const    { return habitat_; }
    long        getPopulation() const { return population_; }
    void setPopulation(const long p)  { population_ = p < 0 ? 0 : p; }
    void setGroup(const char g);

    // --- функції-члени класу ---
    bool      operator==(const Antelope& other) const;   // порівняння (усі поля)
    Antelope& operator=(const Antelope& other);          // присвоєння
    Antelope  operator+(const Antelope& other) const;    // складання популяцій

    int  operator[](const int field) const;   // довжина рядка: 0 - назва, 1 - житло (через char*)
    void operator()(const std::string& name, char group,
                    const std::string& habitat, long population);   // ініціалізація

    // --- дружні функції ---
    friend bool     operator==(const Antelope& a, const long population);  // порівняти з числом
    friend Antelope operator+(const Antelope& a, const long extra);        // додати особин
    friend std::ostream& operator<<(std::ostream& out, const Antelope& a);
    friend std::istream& operator>>(std::istream& in, Antelope& a);
};

#endif
