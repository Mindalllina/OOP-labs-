#pragma once
#include <memory>
#include <string>
#include <vector>

// Базовий абстрактний клас «Електроніка» – вершина ієрархії товарів магазину.
// Спільні властивості: операційна система, бренд, модель і ціна.
class Electronics {
public:
    Electronics(const std::wstring& os, const std::wstring& brand, const std::wstring& model, double price);
    virtual ~Electronics() = default;

    // --- гетери ---
    int getId() const { return id_; }
    std::wstring getOs() const { return os_; }
    std::wstring getBrand() const { return brand_; }
    std::wstring getModel() const { return model_; }
    double getPrice() const { return price_; }

    // --- сетери (перевіряють дані і кидають ValidationError) ---
    void setId(int id) { id_ = id; }
    void setOs(const std::wstring& os);
    void setBrand(const std::wstring& brand);
    void setModel(const std::wstring& model);
    void setPrice(double price);

    // --- віртуальні методи, які кожен нащадок реалізує по-своєму ---
    virtual std::wstring getType() const = 0;            // «Телефон», «Планшет», «Ноутбук»
    virtual wchar_t typeTag() const = 0;                 // 'P', 'T', 'L' – позначка у файлі
    virtual std::wstring details() const = 0;            // коротко про особливості (для таблиці)
    virtual std::wstring show() const;                   // повна інформація про товар
    virtual std::wstring serialize() const;              // рядок для запису у файл
    virtual std::unique_ptr<Electronics> clone() const = 0;   // копія (для безпечного редагування)

    // допустимі значення для випадних списків
    static const std::vector<std::wstring>& osList();
    static const std::vector<std::wstring>& brandList();

protected:
    static std::wstring yesNo(bool value) { return value ? L"так" : L"ні"; }
    static std::wstring flag(bool value) { return value ? L"1" : L"0"; }

private:
    int id_ = 0;
    std::wstring os_;
    std::wstring brand_;
    std::wstring model_;
    double price_ = 0;
};
