#pragma once
#include "Laptop.h"
#include "Phone.h"
#include "Tablet.h"
#include <memory>
#include <string>
#include <vector>

// Магазин електроніки: колекція товарів різних типів, пошук, запити і робота з файлом.
// Товари зберігаються як вказівники на базовий клас – це дозволяє використовувати поліморфізм.
// Віконний інтерфейс лише викликає методи цього класу.
class Shop {
public:
    // --- товари ---
    const std::vector<std::unique_ptr<Electronics>>& getItems() const { return items_; }
    int add(std::unique_ptr<Electronics> item);                  // повертає код нового товару
    void replace(int id, std::unique_ptr<Electronics> item);     // зміна: замінює товар відредагованою копією
    void remove(int id);
    const Electronics* find(int id) const;

    // --- пошук і запити ---
    // type: L"" – усі типи, інакше «Телефон», «Планшет», «Ноутбук»
    std::vector<const Electronics*> search(const std::wstring& text, const std::wstring& type) const;
    std::vector<const Electronics*> singleSimPhones() const;    // телефони на одну SIM-карту
    std::vector<const Electronics*> tabletsWithStylus() const;  // планшети з підтримкою стілуса
    std::vector<const Electronics*> laptopsWithWifi() const;    // ноутбуки з Wi-Fi

    // --- підрахунки ---
    int count(const std::wstring& type) const;
    double totalValue() const;

    // --- файли ---
    void load(const std::wstring& path);                         // кидає ValidationError при помилці
    void save(const std::wstring& path);
    bool isModified() const { return modified_; }
    void clear();

    static std::unique_ptr<Electronics> parseLine(const std::wstring& line);   // «фабрика»: рядок -> об'єкт

private:
    std::vector<std::unique_ptr<Electronics>> items_;
    int lastId_ = 0;
    bool modified_ = false;
};
