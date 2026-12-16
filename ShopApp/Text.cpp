#include "Text.h"
#include "ValidationError.h"
#include <cwchar>
#include <cwctype>
#include <codecvt>
#include <locale>

#pragma GCC diagnostic ignored "-Wdeprecated-declarations"

std::wstring Text::fromUtf8(const std::string& s) {
    std::wstring_convert<std::codecvt_utf8_utf16<wchar_t>> conv;
    return conv.from_bytes(s);
}

std::string Text::toUtf8(const std::wstring& s) {
    std::wstring_convert<std::codecvt_utf8_utf16<wchar_t>> conv;
    return conv.to_bytes(s);
}

std::wstring Text::trim(const std::wstring& s) {
    size_t a = 0, b = s.size();
    while (a < b && iswspace(s[a])) ++a;
    while (b > a && iswspace(s[b - 1])) --b;
    return s.substr(a, b - a);
}

std::vector<std::wstring> Text::split(const std::wstring& s, const wchar_t sep) {
    std::vector<std::wstring> parts(1);
    for (wchar_t c : s) {
        if (c == sep) parts.emplace_back();
        else parts.back() += c;
    }
    return parts;
}

std::wstring Text::join(const std::vector<std::wstring>& parts, const std::wstring& sep) {
    std::wstring r;
    for (size_t i = 0; i < parts.size(); ++i) r += (i ? sep : L"") + parts[i];
    return r;
}

int Text::toInt(const std::wstring& s, const std::wstring& field) {
    std::wstring t = trim(s);
    wchar_t* end = nullptr;
    long v = wcstol(t.c_str(), &end, 10);
    if (t.empty() || *end != L'\0' || v < -1000000000L || v > 1000000000L) throw ValidationError(field, s);
    return (int)v;
}

double Text::toDouble(const std::wstring& s, const std::wstring& field) {
    std::wstring t = trim(s);
    for (wchar_t& c : t) if (c == L',') c = L'.';           // дозволяємо і кому, і крапку
    wchar_t* end = nullptr;
    double v = wcstod(t.c_str(), &end);
    if (t.empty() || *end != L'\0') throw ValidationError(field, s);
    return v;
}

std::wstring Text::money(const double value) {
    wchar_t buf[32];
    swprintf(buf, 32, L"%.2f", value);
    return buf;
}

std::wstring Text::lower(const std::wstring& s) {
    std::wstring r = s;
    for (wchar_t& c : r) {
        if (c >= L'A' && c <= L'Z') c += 32;
        else if (c >= 0x410 && c <= 0x42F) c += 0x20;      // А–Я
        else if (c >= 0x400 && c <= 0x40F) c += 0x50;      // Є, І, Ї …
        else if (c == 0x490) c = 0x491;                     // Ґ
    }
    return r;
}
