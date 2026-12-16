#include "Tablet.h"
#include "Text.h"
#include "ValidationError.h"
#include <algorithm>

Tablet::Tablet(const std::wstring& os, const std::wstring& brand, const std::wstring& model, double price,
               int memoryGb, bool cardSlot, const std::wstring& material, bool stylus)
    : Electronics(os, brand, model, price) {
    setMemoryGb(memoryGb);
    setCardSlot(cardSlot);
    setMaterial(material);
    setStylus(stylus);
}

const std::vector<std::wstring>& Tablet::materials() {
    static const std::vector<std::wstring> list = {L"пластик", L"метал", L"скло"};
    return list;
}

void Tablet::setMemoryGb(const int gb) {
    if (gb < 8 || gb > 2048) throw ValidationError(L"Вбудована пам'ять", std::to_wstring(gb));
    memoryGb_ = gb;
}

void Tablet::setMaterial(const std::wstring& material) {
    const auto& list = materials();
    if (std::find(list.begin(), list.end(), material) == list.end()) throw ValidationError(L"Матеріал корпусу", material);
    material_ = material;
}

std::wstring Tablet::details() const {
    return std::to_wstring(memoryGb_) + L" ГБ" + (cardSlot_ ? L" + карта" : L"") + L", " + material_ +
           (stylus_ ? L", стілус" : L"");
}

std::wstring Tablet::show() const {
    return Electronics::show() +
           L"Вбудована пам'ять: " + std::to_wstring(memoryGb_) + L" ГБ\r\n" +
           L"Розширення картою пам'яті: " + yesNo(cardSlot_) + L"\r\n" +
           L"Матеріал корпусу: " + material_ + L"\r\n" +
           L"Підтримка стілуса: " + yesNo(stylus_) + L"\r\n";
}

std::wstring Tablet::serialize() const {
    return Electronics::serialize() + L"|" + std::to_wstring(memoryGb_) + L"|" + flag(cardSlot_) + L"|" + material_ +
           L"|" + flag(stylus_);
}

std::unique_ptr<Tablet> Tablet::parse(const std::vector<std::wstring>& p) {
    // T|код|ОС|бренд|модель|ціна|пам'ять|карта|матеріал|стілус
    if (p.size() != 10) throw ValidationError(L"Рядок файлу (планшет)", Text::join(p, L"|"));
    auto tablet = std::make_unique<Tablet>(p[2], p[3], p[4], Text::toDouble(p[5], L"Ціна"),
                                           Text::toInt(p[6], L"Вбудована пам'ять"), p[7] == L"1", p[8], p[9] == L"1");
    tablet->setId(Text::toInt(p[1], L"Код товару"));
    return tablet;
}
