// Name.cpp
#include "Name.h"

bool Name::operator<(const Name& other) const {
    if (surname_ != other.surname_) return surname_ < other.surname_;   // спочатку прізвище
    return firstName_ < other.firstName_;                               // потім ім'я
}

bool Name::startsWith(const std::string& prefix) const {
    return surname_.compare(0, prefix.size(), prefix) == 0;   // працює і для кириличних літер (UTF-8)
}
