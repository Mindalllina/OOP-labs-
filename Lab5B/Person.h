// Person.h — особа: ім'я та вік. operator< — функція порівняння по імені, operator() — функтор по віку
#ifndef PERSON_H
#define PERSON_H
#include <string>

class Person {
public:
    Person();                                        // КзаУ — конструктор за умовчанням
    explicit Person(const std::string& name);        // КзП для name
    explicit Person(const int age);                  // КзП для age
    Person(const std::string& name, const int age);

    const std::string& get_name() const { return name_; }
    int get_age() const { return age_; }

    bool operator<(const Person& other) const;                    // порівняння по name
    bool operator()(const Person& a, const Person& b) const;      // функтор: порівняння по age
private:
    std::string name_;
    int age_;
};
#endif
