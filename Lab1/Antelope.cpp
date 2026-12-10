// Antelope.cpp — реалізація класу Antelope
#include "Antelope.h"
#include "TextUtil.h"

Antelope::Antelope()
    : name_("Невідома"), group_('A'), habitat_("Невідомо"), population_(0) {
}

Antelope::Antelope(const std::string& name, char group,
                   const std::string& habitat, long population)
    : name_(name), group_('A'), habitat_(habitat), population_(0) {
    setGroup(group);            // перевірка коректності через set
    setPopulation(population);
}

Antelope::Antelope(const Antelope& other)
    : name_(other.name_), group_(other.group_),
      habitat_(other.habitat_), population_(other.population_) {
}

Antelope::~Antelope() {}

std::string Antelope::getName() const       { return name_; }
char        Antelope::getGroup() const      { return group_; }
std::string Antelope::getHabitat() const    { return habitat_; }
long        Antelope::getPopulation() const { return population_; }

std::string Antelope::getGroupDescription() const {
    switch (group_) {
        case 'A': return "справжні";
        case 'B': return "коров'ячі";
        case 'H': return "кінські";
        default:  return "?";
    }
}

void Antelope::setName(const std::string& name)       { name_ = name; }
void Antelope::setHabitat(const std::string& habitat) { habitat_ = habitat; }

void Antelope::setGroup(const char group) {
    // дозволені лише A, B, H (великі або малі літери)
    char g = group;
    if (g >= 'a' && g <= 'z') g = static_cast<char>(g - 'a' + 'A');
    if (g == 'A' || g == 'B' || g == 'H') group_ = g;
}

void Antelope::setPopulation(const long population) {
    population_ = (population < 0) ? 0 : population;
}

void Antelope::show(std::ostream& out) const {
    out << TextUtil::padRight(name_, 14)
        << TextUtil::padRight(std::string(1, group_), 5)
        << TextUtil::padRight(habitat_, 12)
        << TextUtil::padLeft(std::to_string(population_), 12) << '\n';
}
