// PhoneBook.h — асоціативний масив map<Name, Number>
#ifndef PHONE_BOOK_H
#define PHONE_BOOK_H
#include "Name.h"
#include "Number.h"
#include <map>
#include <string>
#include <istream>
#include <ostream>

class PhoneBook {
public:
    int  load(std::istream& in);                                   // заповнення з потоку, повертає кількість
    void add(const Name& name, const Number& number);
    void printAll(std::ostream& out) const;
    const Number& find(const Name& name) const;                    // пошук по ключу; кидає NotFoundError
    int  printByLetter(std::ostream& out, const std::string& letter) const;
    int  removeByLetter(const std::string& letter);                // повертає кількість видалених
    int  size() const { return static_cast<int>(book_.size()); }
private:
    std::map<Name, Number> book_;
};
#endif
