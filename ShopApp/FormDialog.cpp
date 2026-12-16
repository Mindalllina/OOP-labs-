#include "FormDialog.h"
#include "Ui.h"

FormDialog::FormDialog(const std::wstring& title, const std::vector<FormField>& fields, OkHandler onOk)
    : title_(title), fields_(fields), onOk_(onOk) {}

bool FormDialog::show(HWND parent) {
    static bool registered = false;
    if (!registered) {
        WNDCLASSW wc = {};
        wc.lpfnWndProc = windowProc;
        wc.hInstance = GetModuleHandleW(nullptr);
        wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
        wc.hbrBackground = (HBRUSH)(COLOR_BTNFACE + 1);
        wc.lpszClassName = L"ShopFormDialog";
        RegisterClassW(&wc);
        registered = true;
    }
    const int w = 460, h = 90 + 34 * (int)fields_.size();
    RECT pr; GetWindowRect(parent, &pr);
    hwnd_ = CreateWindowExW(WS_EX_DLGMODALFRAME, L"ShopFormDialog", title_.c_str(),
                            WS_POPUP | WS_CAPTION | WS_SYSMENU,
                            pr.left + (pr.right - pr.left - w) / 2, pr.top + (pr.bottom - pr.top - h) / 2, w, h,
                            parent, nullptr, GetModuleHandleW(nullptr), this);
    createControls();
    EnableWindow(parent, FALSE);                             // модальність: головне вікно недоступне
    ShowWindow(hwnd_, SW_SHOW);
    if (!inputs_.empty()) SetFocus(inputs_[0]);
    MSG msg;
    while (!done_ && GetMessageW(&msg, nullptr, 0, 0) > 0) {
        if (!IsDialogMessageW(hwnd_, &msg)) { TranslateMessage(&msg); DispatchMessageW(&msg); }
    }
    EnableWindow(parent, TRUE);
    SetForegroundWindow(parent);
    DestroyWindow(hwnd_);
    return saved_;
}

void FormDialog::createControls() {
    int y = 14;
    for (const auto& f : fields_) {
        Ui::label(hwnd_, f.label + L":", 14, y + 3, 150, 22);
        HWND input;
        if (f.checkbox) {
            input = CreateWindowExW(0, L"BUTTON", L"так", WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_AUTOCHECKBOX,
                                    170, y, 260, 24, hwnd_, nullptr, nullptr, nullptr);
            SendMessageW(input, BM_SETCHECK, f.value == L"1" ? BST_CHECKED : BST_UNCHECKED, 0);
        } else if (!f.options.empty()) {
            input = CreateWindowExW(0, L"COMBOBOX", L"", WS_CHILD | WS_VISIBLE | WS_TABSTOP | CBS_DROPDOWNLIST | WS_VSCROLL,
                                    170, y, 260, 200, hwnd_, nullptr, nullptr, nullptr);
            int sel = 0;
            for (size_t i = 0; i < f.options.size(); ++i) {
                SendMessageW(input, CB_ADDSTRING, 0, (LPARAM)f.options[i].c_str());
                if (f.options[i] == f.value) sel = (int)i;
            }
            SendMessageW(input, CB_SETCURSEL, sel, 0);
        } else {
            input = CreateWindowExW(WS_EX_CLIENTEDGE, L"EDIT", f.value.c_str(),
                                    WS_CHILD | WS_VISIBLE | WS_TABSTOP | ES_AUTOHSCROLL,
                                    170, y, 260, 24, hwnd_, nullptr, nullptr, nullptr);
        }
        Ui::setFont(input);
        inputs_.push_back(input);
        y += 34;
    }
    Ui::setFont(CreateWindowExW(0, L"BUTTON", L"Зберегти", WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_DEFPUSHBUTTON,
                                230, y + 6, 100, 28, hwnd_, (HMENU)IDOK, nullptr, nullptr));
    Ui::setFont(CreateWindowExW(0, L"BUTTON", L"Скасувати", WS_CHILD | WS_VISIBLE | WS_TABSTOP,
                                336, y + 6, 94, 28, hwnd_, (HMENU)IDCANCEL, nullptr, nullptr));
}

std::vector<std::wstring> FormDialog::collect() const {
    std::vector<std::wstring> values;
    for (size_t i = 0; i < inputs_.size(); ++i) {
        if (fields_[i].checkbox) values.push_back(SendMessageW(inputs_[i], BM_GETCHECK, 0, 0) == BST_CHECKED ? L"1" : L"0");
        else values.push_back(Ui::getText(inputs_[i]));
    }
    return values;
}

LRESULT CALLBACK FormDialog::windowProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == WM_NCCREATE) SetWindowLongPtrW(hwnd, GWLP_USERDATA, (LONG_PTR)((CREATESTRUCTW*)lp)->lpCreateParams);
    FormDialog* self = (FormDialog*)GetWindowLongPtrW(hwnd, GWLP_USERDATA);
    switch (msg) {
    case WM_COMMAND:
        if (LOWORD(wp) == IDOK && self->onOk_(self->collect())) { self->saved_ = true; self->done_ = true; }
        else if (LOWORD(wp) == IDCANCEL) self->done_ = true;
        return 0;
    case WM_CLOSE:
        self->done_ = true;
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}
