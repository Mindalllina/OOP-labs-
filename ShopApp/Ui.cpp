#include "Ui.h"

HFONT Ui::font() {
    static HFONT f = CreateFontW(-15, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
                                 CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
    return f;
}

void Ui::setFont(HWND control) { SendMessageW(control, WM_SETFONT, (WPARAM)font(), TRUE); }

HWND Ui::label(HWND parent, const std::wstring& text, int x, int y, int w, int h) {
    HWND l = CreateWindowExW(0, L"STATIC", text.c_str(), WS_CHILD | WS_VISIBLE, x, y, w, h, parent, nullptr, nullptr, nullptr);
    setFont(l);
    return l;
}

HWND Ui::button(HWND parent, const std::wstring& text, int id) {
    HWND b = CreateWindowExW(0, L"BUTTON", text.c_str(), WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_PUSHBUTTON,
                             0, 0, 10, 10, parent, (HMENU)(INT_PTR)id, nullptr, nullptr);
    setFont(b);
    return b;
}

std::wstring Ui::getText(HWND control) {
    int n = GetWindowTextLengthW(control);
    std::wstring s(n, L'\0');
    if (n) GetWindowTextW(control, &s[0], n + 1);
    return s;
}

void Ui::error(HWND parent, const std::wstring& text) { MessageBoxW(parent, text.c_str(), L"Помилка", MB_OK | MB_ICONWARNING); }

void Ui::info(HWND parent, const std::wstring& title, const std::wstring& text) {
    MessageBoxW(parent, text.c_str(), title.c_str(), MB_OK | MB_ICONINFORMATION);
}
