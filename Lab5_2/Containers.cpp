// Containers.cpp
#include "Containers.h"
#include <numeric>
#include <algorithm>

// функтори (об'єкти-функції) замість лямбд — лямбди будуть у ЛР7
struct IsNegative {
    bool operator()(int x) const { return x < 0; }
};
struct ByGrade {
    bool operator()(const std::pair<const std::string, int>& a,
                    const std::pair<const std::string, int>& b) const { return a.second < b.second; }
};

long Containers::vectorSum(const std::vector<int>& v) {
    return std::accumulate(v.begin(), v.end(), 0L);          // алгоритм STL
}

void Containers::removeNegatives(std::list<int>& l) {
    l.remove_if(IsNegative());                                // метод list + функтор
}

std::map<std::string, int>::const_iterator
Containers::minGrade(const std::map<std::string, int>& m) {
    if (m.empty()) throw EmptyContainerError();
    return std::min_element(m.begin(), m.end(), ByGrade());  // алгоритм STL + функтор
}
