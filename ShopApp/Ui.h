#pragma once
#include <windows.h>
#include <string>

// Невеликі допоміжні функції для елементів керування Win32.
class Ui {
public:
    static HFONT font();
    static void setFont(HWND control);
    static HWND label(HWND parent, const std::wstring& text, int x, int y, int w, int h);
    static HWND button(HWND parent, const std::wstring& text, int id);
    static std::wstring getText(HWND control);
    static void error(HWND parent, const std::wstring& text);
    static void info(HWND parent, const std::wstring& title, const std::wstring& text);
};
