// AntelopeTable.cpp
#include "AntelopeTable.h"
#include <iostream>
#include "TextUtil.h"

static void printHeader(const std::string& title) {
    std::cout << "\n=== " << title << " ===\n";
    std::cout << TextUtil::padRight("Назва", 14)
              << TextUtil::padRight("Гр.", 5)
              << TextUtil::padRight("Житло", 12)
              << TextUtil::padLeft("Популяція", 12) << '\n';
    std::cout << std::string(43, '-') << '\n';
}

void AntelopeTable::print(const Antelope* items, const int count, const std::string& title) {
    printHeader(title);
    for (const Antelope* p = items; p < items + count; ++p)   // без індексації []
        p->show(std::cout);
}

void AntelopeTable::printWithGetters(const Antelope* items, const int count, const std::string& title) {
    printHeader(title + " (через get)");
    for (int i = 0; i < count; ++i) {
        const Antelope* p = items + i;
        std::cout << TextUtil::padRight(p->getName(), 14)
                  << TextUtil::padRight(std::string(1, p->getGroup()), 5)
                  << TextUtil::padRight(p->getHabitat(), 12)
                  << TextUtil::padLeft(std::to_string(p->getPopulation()), 12)
                  << "   (" << p->getGroupDescription() << ")\n";
    }
}

void AntelopeTable::printLegend() {
    std::cout << "A - справжні антилопи, B - коров'ячі антилопи, H - кінські антилопи\n";
}
