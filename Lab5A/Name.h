// Name.h — ключ телефонної книжки (first): прізвище та ім'я
#ifndef NAME_H
#define NAME_H
#include <string>

class Name {
public:
    Name() {}
    Name(const std::string& surname, const std::string& firstName)
        : surname_(surname), firstName_(firstName) {}
    std::string get() const { return surname_ + " " + firstName_; }   // функція виведення
    const std::string& surname() const { return surname_; }
    bool operator<(const Name& other) const;                         // впорядкування по імені
    bool startsWith(const std::string& prefix) const;                // прізвище починається з prefix
private:
    std::string surname_;
    std::string firstName_;
};
#endif
