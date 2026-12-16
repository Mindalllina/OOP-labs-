#pragma once
#include "FormDialog.h"
#include "Shop.h"
#include <windows.h>
#include <string>
#include <vector>

// Головне вікно програми: меню, пошук, фільтр за типом, таблиця товарів, панель деталей,
// кнопки і рядок стану. Обробники подій лише викликають методи класу Shop і оновлюють таблицю.
class MainWindow {
public:
    explicit MainWindow(const std::wstring& dataFile);
    bool create(HINSTANCE inst, int show);
    HWND handle() const { return hwnd_; }
    HACCEL accelerators() const { return accel_; }

private:
    enum class Mode { All, SingleSim, Stylus, Wifi };     // що показує таблиця: пошук або один із запитів

    static LRESULT CALLBACK windowProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp);
    LRESULT handle(UINT msg, WPARAM wp, LPARAM lp);

    void createMenu();
    void createControls();
    void layout(int width, int height);
    void onCommand(int id, int code);
    void onNotify(NMHDR* nm);

    // таблиця і панель деталей
    void refreshTable();
    void refreshDetails();
    void refreshStatus();
    int selectedId() const;
    void selectById(int id);
    std::wstring typeFilter() const;
    void runQuery(Mode mode);

    // дії з товарами (викликаються з меню, кнопок і подвійного кліку)
    void addItem(wchar_t tag);
    void editItem();
    void deleteItem();
    std::vector<FormField> fieldsFor(wchar_t tag, const Electronics* item) const;
    std::unique_ptr<Electronics> build(wchar_t tag, const std::vector<std::wstring>& v) const;
    void apply(Electronics& item, const std::vector<std::wstring>& v) const;

    // файли
    void newFile();
    void openFile();
    bool saveFile(bool askName);
    bool confirmDiscard();
    bool chooseFile(bool save, std::wstring& path);
    std::wstring describe(const class ValidationError& e) const;

    Shop shop_;
    std::wstring file_;
    Mode mode_ = Mode::All;
    HWND hwnd_ = nullptr, search_ = nullptr, type_ = nullptr, table_ = nullptr, details_ = nullptr, status_ = nullptr;
    HWND searchLabel_ = nullptr, typeLabel_ = nullptr, tableLabel_ = nullptr, detailsLabel_ = nullptr, reset_ = nullptr;
    HWND buttons_[6] = {};
    HACCEL accel_ = nullptr;
};
