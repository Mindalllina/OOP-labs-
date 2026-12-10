// TextUtil.h — вирівнювання тексту з українськими літерами (UTF-8)
#ifndef TEXT_UTIL_H
#define TEXT_UTIL_H

#include <string>

namespace TextUtil {
    // кількість символів (а не байтів) у рядку UTF-8
    int length(const std::string& s);
    // доповнює рядок пробілами праворуч до потрібної ширини
    std::string padRight(const std::string& s, const int width);
    // доповнює рядок пробілами ліворуч (для чисел)
    std::string padLeft(const std::string& s, const int width);
}

#endif
