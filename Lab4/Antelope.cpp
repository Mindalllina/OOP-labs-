// Antelope.cpp
#include "Antelope.h"
#include "TextUtil.h"

Antelope::Antelope() : name_("Невідома"), group_('A'), habitat_("Невідомо"), population_(0) {}

Antelope::Antelope(const std::string& name, char group, const std::string& habitat, long population)
    : name_(name), group_('A'), habitat_(habitat), population_(0) {
    setGroup(group);
    setPopulation(population);
}

Antelope::Antelope(const Antelope& other)
    : name_(other.name_), group_(other.group_), habitat_(other.habitat_), population_(other.population_) {}

void Antelope::setGroup(const char g) {
    char c = (g >= 'a' && g <= 'z') ? static_cast<char>(g - 'a' + 'A') : g;
    if (c == 'A' || c == 'B' || c == 'H') group_ = c;
}

bool Antelope::operator==(const Antelope& other) const {
    return name_ == other.name_ && group_ == other.group_ &&
           habitat_ == other.habitat_ && population_ == other.population_;
}

Antelope& Antelope::operator=(const Antelope& other) {
    if (this != &other) {          // захист від самоприсвоєння a = a
        name_ = other.name_;
        group_ = other.group_;
        habitat_ = other.habitat_;
        population_ = other.population_;
    }
    return *this;
}

Antelope Antelope::operator+(const Antelope& other) const {
    // нова "сумарна" антилопа: назва першої, популяція = сума
    return Antelope(name_ + "+" + other.name_, group_, habitat_, population_ + other.population_);
}

int Antelope::operator[](const int field) const {
    const char* text = (field == 0) ? name_.c_str() : habitat_.c_str();   // рядок типу char*
    int length = 0;
    for (const char* p = text; *p; ++p)
        if ((static_cast<unsigned char>(*p) & 0xC0) != 0x80) ++length;     // рахуємо літери, не байти
    return length;
}

void Antelope::operator()(const std::string& name, char group, const std::string& habitat, long population) {
    name_ = name;
    habitat_ = habitat;
    setGroup(group);
    setPopulation(population);
}

bool operator==(const Antelope& a, const long population) {
    return a.population_ == population;
}

Antelope operator+(const Antelope& a, const long extra) {
    return Antelope(a.name_, a.group_, a.habitat_, a.population_ + extra);
}

std::ostream& operator<<(std::ostream& out, const Antelope& a) {
    out << TextUtil::padRight(a.name_, 16) << TextUtil::padRight(std::string(1, a.group_), 5)
        << TextUtil::padRight(a.habitat_, 12) << TextUtil::padLeft(std::to_string(a.population_), 10);
    return out;
}

std::istream& operator>>(std::istream& in, Antelope& a) {
    std::string name, habitat; char group; long population;
    if (in >> name >> group >> habitat >> population)
        a(name, group, habitat, population);     // використовуємо перевантажений ()
    return in;
}
