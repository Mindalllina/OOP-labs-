#pragma once
#include <string>
#include <vector>

// Допоміжні статичні функції роботи з текстом (UTF-8 у файлі, UTF-16 у вікнах Windows).
class Text {
public:
    static std::wstring fromUtf8(const std::string& s);
    static std::string toUtf8(const std::wstring& s);
    static std::wstring trim(const std::wstring& s);
    static std::vector<std::wstring> split(const std::wstring& s, wchar_t sep);
    static std::wstring join(const std::vector<std::wstring>& parts, const std::wstring& sep);
    static int toInt(const std::wstring& s, const std::wstring& field);
    static double toDouble(const std::wstring& s, const std::wstring& field);
    static std::wstring money(double value);
    static std::wstring lower(const std::wstring& s);
};
