#include "Shop.h"
#include "Text.h"
#include "ValidationError.h"
#include <algorithm>
#include <fstream>

int Shop::add(std::unique_ptr<Electronics> item) {
    item->setId(++lastId_);
    items_.push_back(std::move(item));
    modified_ = true;
    return lastId_;
}

void Shop::replace(const int id, std::unique_ptr<Electronics> item) {
    for (auto& p : items_) {
        if (p->getId() == id) {
            item->setId(id);
            p = std::move(item);              // старий об'єкт видаляється автоматично (unique_ptr)
            modified_ = true;
            return;
        }
    }
    throw ValidationError(L"Код товару", std::to_wstring(id));
}

void Shop::remove(const int id) {
    auto it = std::find_if(items_.begin(), items_.end(), [id](const auto& p) { return p->getId() == id; });
    if (it == items_.end()) throw ValidationError(L"Код товару", std::to_wstring(id));
    items_.erase(it);
    modified_ = true;
}

const Electronics* Shop::find(const int id) const {
    for (const auto& p : items_) if (p->getId() == id) return p.get();
    return nullptr;
}

std::vector<const Electronics*> Shop::search(const std::wstring& text, const std::wstring& type) const {
    std::wstring q = Text::lower(Text::trim(text));
    std::vector<const Electronics*> result;
    for (const auto& p : items_) {
        if (!type.empty() && p->getType() != type) continue;
        // шукаємо в усіх текстових властивостях: тип, бренд, модель, ОС, характеристики
        std::wstring all = Text::lower(p->getType() + L" " + p->getBrand() + L" " + p->getModel() + L" " +
                                       p->getOs() + L" " + p->details());
        if (q.empty() || all.find(q) != std::wstring::npos) result.push_back(p.get());
    }
    return result;
}

std::vector<const Electronics*> Shop::singleSimPhones() const {
    std::vector<const Electronics*> result;
    for (const auto& p : items_) {
        const Phone* phone = dynamic_cast<const Phone*>(p.get());   // лише телефони
        if (phone && phone->isSingleSim()) result.push_back(phone);
    }
    return result;
}

std::vector<const Electronics*> Shop::tabletsWithStylus() const {
    std::vector<const Electronics*> result;
    for (const auto& p : items_) {
        const Tablet* tablet = dynamic_cast<const Tablet*>(p.get());
        if (tablet && tablet->hasStylus()) result.push_back(tablet);
    }
    return result;
}

std::vector<const Electronics*> Shop::laptopsWithWifi() const {
    std::vector<const Electronics*> result;
    for (const auto& p : items_) {
        const Laptop* laptop = dynamic_cast<const Laptop*>(p.get());
        if (laptop && laptop->hasWifi()) result.push_back(laptop);
    }
    return result;
}

int Shop::count(const std::wstring& type) const {
    return (int)std::count_if(items_.begin(), items_.end(),
                              [&](const auto& p) { return type.empty() || p->getType() == type; });
}

double Shop::totalValue() const {
    double sum = 0;
    for (const auto& p : items_) sum += p->getPrice();
    return sum;
}

std::unique_ptr<Electronics> Shop::parseLine(const std::wstring& line) {
    std::vector<std::wstring> f = Text::split(line, L'|');
    if (f[0] == L"P") return Phone::parse(f);
    if (f[0] == L"T") return Tablet::parse(f);
    if (f[0] == L"L") return Laptop::parse(f);
    throw ValidationError(L"Тип товару", f[0]);
}

void Shop::load(const std::wstring& path) {
    std::ifstream in(Text::toUtf8(path));
    if (!in) throw ValidationError(L"Файл", path);
    std::vector<std::unique_ptr<Electronics>> loaded;     // читаємо в тимчасовий список: при помилці дані не псуються
    int maxId = 0;
    std::string raw;
    int lineNo = 0;
    while (std::getline(in, raw)) {
        ++lineNo;
        if (lineNo == 1 && raw.size() >= 3 && (unsigned char)raw[0] == 0xEF) raw = raw.substr(3);   // BOM
        if (!raw.empty() && raw.back() == '\r') raw.pop_back();
        std::wstring line = Text::fromUtf8(raw);
        if (Text::trim(line).empty() || line[0] == L'#') continue;          // порожні рядки і коментарі
        try {
            auto item = parseLine(line);
            for (const auto& p : loaded)
                if (p->getId() == item->getId()) throw ValidationError(L"Повторний код товару", std::to_wstring(item->getId()));
            maxId = std::max(maxId, item->getId());
            loaded.push_back(std::move(item));
        } catch (const ValidationError& e) {
            throw ValidationError(L"Рядок " + std::to_wstring(lineNo) + L": " + e.getField(), e.getValue());
        }
    }
    items_ = std::move(loaded);
    lastId_ = maxId;
    modified_ = false;
}

void Shop::save(const std::wstring& path) {
    std::ofstream out(Text::toUtf8(path), std::ios::binary);
    if (!out) throw ValidationError(L"Файл", path);
    out << "# ShopApp – магазин електроніки\n"
           "# P|код|ОС|бренд|модель|ціна|діагональ|SIM|батарея мА·год|розмова год|очікування год\n"
           "# T|код|ОС|бренд|модель|ціна|пам'ять ГБ|карта пам'яті|матеріал|стілус\n"
           "# L|код|ОС|бренд|модель|ціна|клавіатура|динаміки|мікрофон|роз'єм|Wi-Fi|Bluetooth|NFC\n";
    for (const auto& p : items_) out << Text::toUtf8(p->serialize()) << "\n";
    if (!out) throw ValidationError(L"Файл", path);
    modified_ = false;
}

void Shop::clear() {
    items_.clear();
    lastId_ = 0;
    modified_ = false;
}
