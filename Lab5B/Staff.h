// Staff.h — робота з Person: два контейнери map (по імені — operator<, по віку — функтор)
#ifndef STAFF_H
#define STAFF_H
#include "Person.h"
#include <map>
#include <string>
#include <istream>
#include <ostream>

class Staff {
public:
    enum class Field { Name, Age };
    enum class Order { ByName, ByAge };

    int  insert(std::istream& in);                                 // заповнення з потоку
    void insert(const Person& p, const std::string& position);     // вставка одного
    void print(std::ostream& out, const Order order) const;        // усі поля
    void printField(std::ostream& out, const Field field) const;   // одне поле
    void removeByName(const std::string& name);                    // кидає NotFoundError
    bool findByName(const std::string& name, Person& found, std::string& position) const;
    int  printByAge(std::ostream& out, const int age) const;       // пошук по віку
    int  size() const { return static_cast<int>(byName_.size()); }
private:
    std::map<Person, std::string>         byName_;   // ключ впорядковує Person::operator<
    std::map<Person, std::string, Person> byAge_;    // ключ впорядковує функтор Person::operator()
    static void line(std::ostream& out, const Person& p, const std::string& position);
};
#endif
