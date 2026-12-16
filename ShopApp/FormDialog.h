#pragma once
#include <windows.h>
#include <functional>
#include <string>
#include <vector>

// Поле форми: підпис, початкове значення, варіанти (для випадного списку) або прапорець.
struct FormField {
    std::wstring label;
    std::wstring value;
    std::vector<std::wstring> options;   // не порожній -> випадний список
    bool checkbox = false;               // значення "1"/"0"
};

// Модальне вікно введення/редагування даних. Кнопка «Зберегти» викликає onOk;
// якщо дані хибні, onOk повертає false і вікно залишається відкритим.
class FormDialog {
public:
    using OkHandler = std::function<bool(const std::vector<std::wstring>&)>;
    FormDialog(const std::wstring& title, const std::vector<FormField>& fields, OkHandler onOk);
    bool show(HWND parent);                                 // true, якщо дані збережено

private:
    static LRESULT CALLBACK windowProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp);
    void createControls();
    std::vector<std::wstring> collect() const;

    std::wstring title_;
    std::vector<FormField> fields_;
    OkHandler onOk_;
    HWND hwnd_ = nullptr;
    std::vector<HWND> inputs_;
    bool done_ = false;
    bool saved_ = false;
};
