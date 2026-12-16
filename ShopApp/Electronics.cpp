#include "Electronics.h"
#include "Text.h"
#include "ValidationError.h"
#include <algorithm>

namespace {
bool inList(const std::vector<std::wstring>& list, const std::wstring& value) {
    return std::find(list.begin(), list.end(), value) != list.end();
}
}

Electronics::Electronics(const std::wstring& os, const std::wstring& brand, const std::wstring& model, double price) {
    // конструктор використовує сетери, тому об'єкт одразу створюється з перевіреними даними
    setOs(os);
    setBrand(brand);
    setModel(model);
    setPrice(price);
}

const std::vector<std::wstring>& Electronics::osList() {
    static const std::vector<std::wstring> list = {L"Android", L"iOS", L"Windows", L"macOS"};
    return list;
}

const std::vector<std::wstring>& Electronics::brandList() {
    static const std::vector<std::wstring> list = {L"Samsung", L"Apple", L"Sony", L"Asus"};
    return list;
}

void Electronics::setOs(const std::wstring& os) {
    if (!inList(osList(), os)) throw ValidationError(L"Операційна система", os);
    os_ = os;
}

void Electronics::setBrand(const std::wstring& brand) {
    if (!inList(brandList(), brand)) throw ValidationError(L"Бренд", brand);
    brand_ = brand;
}

void Electronics::setModel(const std::wstring& model) {
    std::wstring m = Text::trim(model);
    if (m.size() < 2 || m.size() > 40 || m.find(L'|') != std::wstring::npos) throw ValidationError(L"Модель", model);
    model_ = m;
}

void Electronics::setPrice(const double price) {
    if (!(price > 0 && price <= 500000)) throw ValidationError(L"Ціна", Text::money(price));
    price_ = price;
}

std::wstring Electronics::show() const {
    return L"Тип: " + getType() + L"\r\n" +
           L"Бренд: " + brand_ + L"\r\n" +
           L"Модель: " + model_ + L"\r\n" +
           L"Операційна система: " + os_ + L"\r\n" +
           L"Ціна: " + Text::money(price_) + L" грн\r\n";
}

std::wstring Electronics::serialize() const {
    // позначка типу|код|ОС|бренд|модель|ціна – далі нащадок дописує свої поля
    return std::wstring(1, typeTag()) + L"|" + std::to_wstring(id_) + L"|" + os_ + L"|" + brand_ + L"|" + model_ +
           L"|" + Text::money(price_);
}
