// Staff.cpp
#include "Staff.h"
#include "NotFoundError.h"
#include <iomanip>

void Staff::line(std::ostream& out, const Person& p, const std::string& position) {
    out << "  " << p.get_name() << ", " << p.get_age() << " р., " << position << '\n';
}

int Staff::insert(std::istream& in) {
    std::string name, position; int age; int n = 0;
    while (in >> name >> age >> position) { insert(Person(name, age), position); ++n; }
    return n;
}

void Staff::insert(const Person& p, const std::string& position) {
    byName_[p] = position;     // впорядкується за ім'ям
    byAge_[p] = position;      // впорядкується за віком
}

void Staff::print(std::ostream& out, const Order order) const {
    if (order == Order::ByName) {
        for (std::map<Person, std::string>::const_iterator it = byName_.begin(); it != byName_.end(); ++it)
            line(out, it->first, it->second);
    } else {
        for (std::map<Person, std::string, Person>::const_iterator it = byAge_.begin(); it != byAge_.end(); ++it)
            line(out, it->first, it->second);
    }
}

void Staff::printField(std::ostream& out, const Field field) const {
    for (std::map<Person, std::string>::const_iterator it = byName_.begin(); it != byName_.end(); ++it) {
        if (field == Field::Name) out << "  " << it->first.get_name() << '\n';
        else out << "  " << it->first.get_age() << '\n';
    }
}

void Staff::removeByName(const std::string& name) {
    std::map<Person, std::string>::iterator it = byName_.find(Person(name));   // КзП для name як ключ пошуку
    if (it == byName_.end()) throw NotFoundError(name);
    byAge_.erase(it->first);     // повний ключ (ім'я + вік) — видаляємо і з другого map
    byName_.erase(it);
}

bool Staff::findByName(const std::string& name, Person& found, std::string& position) const {
    std::map<Person, std::string>::const_iterator it = byName_.find(Person(name));
    if (it == byName_.end()) return false;
    found = it->first;
    position = it->second;
    return true;
}

int Staff::printByAge(std::ostream& out, const int age) const {
    int n = 0;
    // Person(age) має порожнє ім'я, тому lower_bound стає на першу людину цього віку
    std::map<Person, std::string, Person>::const_iterator it = byAge_.lower_bound(Person(age));
    for (; it != byAge_.end() && it->first.get_age() == age; ++it) { line(out, it->first, it->second); ++n; }
    return n;
}
