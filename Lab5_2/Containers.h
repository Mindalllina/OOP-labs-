// Containers.h — ЛР5.2, варіант 1: vector, list, map
#ifndef CONTAINERS_H
#define CONTAINERS_H
#include <vector>
#include <list>
#include <map>
#include <string>

#include "EmptyContainerError.h"

class Containers {
public:
    // 1. сума елементів вектора
    static long vectorSum(const std::vector<int>& v);
    // 2. видалення від'ємних елементів зі списку
    static void removeNegatives(std::list<int>& l);
    // 3. студент з найнижчою оцінкою
    static std::map<std::string, int>::const_iterator
        minGrade(const std::map<std::string, int>& m);
};
#endif
