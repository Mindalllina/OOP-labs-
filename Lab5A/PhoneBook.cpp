// PhoneBook.cpp
#include "PhoneBook.h"
#include "NotFoundError.h"

int PhoneBook::load(std::istream& in) {
    std::string surname, firstName, phone;
    int n = 0;
    while (in >> surname >> firstName >> phone) { add(Name(surname, firstName), Number(phone)); ++n; }
    return n;
}

void PhoneBook::add(const Name& name, const Number& number) {
    book_[name] = number;               // map сам ставить елемент на місце за operator<
}

void PhoneBook::printAll(std::ostream& out) const {
    for (std::map<Name, Number>::const_iterator it = book_.begin(); it != book_.end(); ++it)
        out << "  " << it->first.get() << " -> " << it->second.get() << '\n';
}

const Number& PhoneBook::find(const Name& name) const {
    std::map<Name, Number>::const_iterator it = book_.find(name);   // пошук за O(log n)
    if (it == book_.end()) throw NotFoundError(name);
    return it->second;
}

int PhoneBook::printByLetter(std::ostream& out, const std::string& letter) const {
    int n = 0;
    for (std::map<Name, Number>::const_iterator it = book_.begin(); it != book_.end(); ++it)
        if (it->first.startsWith(letter)) { out << "  " << it->first.get() << " -> " << it->second.get() << '\n'; ++n; }
    return n;
}

int PhoneBook::removeByLetter(const std::string& letter) {
    int n = 0;
    std::map<Name, Number>::iterator it = book_.begin();
    while (it != book_.end()) {
        if (it->first.startsWith(letter)) { it = book_.erase(it); ++n; }   // erase повертає наступний
        else ++it;
    }
    return n;
}
