// TextUtil.cpp
#include "TextUtil.h"

int TextUtil::length(const std::string& s) {
    int n = 0;
    for (const char* p = s.c_str(); *p; ++p)
        if ((static_cast<unsigned char>(*p) & 0xC0) != 0x80) ++n;  // не байт-продовження
    return n;
}

std::string TextUtil::padRight(const std::string& s, const int width) {
    int len = length(s);
    return len >= width ? s + " " : s + std::string(width - len, ' ');
}

std::string TextUtil::padLeft(const std::string& s, const int width) {
    int len = length(s);
    return len >= width ? s : std::string(width - len, ' ') + s;
}
