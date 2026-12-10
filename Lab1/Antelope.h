// Antelope.h — клас "Антилопа" (ЛР1, варіант 1)
#ifndef ANTELOPE_H
#define ANTELOPE_H

#include <string>
#include <ostream>

class Antelope {
private:
    std::string name_;      // назва
    char        group_;     // група: A, B або H
    std::string habitat_;   // житло (континент)
    long        population_;// чисельність популяції

public:
    // Конструктори
    Antelope();                                              // за умовчанням
    Antelope(const std::string& name, char group,
             const std::string& habitat, long population);   // з параметрами
    Antelope(const Antelope& other);                         // копіювання
    Antelope& operator=(const Antelope& other) = default;    // присвоєння (за замовчуванням)
    ~Antelope();

    // get-функції (константні методи)
    std::string getName() const;
    char        getGroup() const;
    std::string getHabitat() const;
    long        getPopulation() const;
    std::string getGroupDescription() const;

    // set-функції (константні параметри)
    void setName(const std::string& name);
    void setGroup(const char group);
    void setHabitat(const std::string& habitat);
    void setPopulation(const long population);

    // show — виводить один рядок таблиці у будь-який потік
    void show(std::ostream& out) const;

};

#endif
