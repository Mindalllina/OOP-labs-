#pragma once
#include "Electronics.h"

// Планшет – успадковується від класу Електроніка.
class Tablet : public Electronics {
public:
    Tablet(const std::wstring& os, const std::wstring& brand, const std::wstring& model, double price,
           int memoryGb, bool cardSlot, const std::wstring& material, bool stylus);

    int getMemoryGb() const { return memoryGb_; }
    bool getCardSlot() const { return cardSlot_; }
    std::wstring getMaterial() const { return material_; }
    bool getStylus() const { return stylus_; }

    void setMemoryGb(int gb);
    void setCardSlot(bool cardSlot) { cardSlot_ = cardSlot; }
    void setMaterial(const std::wstring& material);
    void setStylus(bool stylus) { stylus_ = stylus; }

    bool hasStylus() const { return stylus_; }    // перевірка наявності підтримки стілуса

    std::wstring getType() const override { return L"Планшет"; }
    wchar_t typeTag() const override { return L'T'; }
    std::wstring details() const override;
    std::wstring show() const override;
    std::wstring serialize() const override;
    std::unique_ptr<Electronics> clone() const override { return std::make_unique<Tablet>(*this); }

    static std::unique_ptr<Tablet> parse(const std::vector<std::wstring>& parts);
    static const std::vector<std::wstring>& materials();

private:
    int memoryGb_ = 0;             // обсяг вбудованої пам'яті, ГБ
    bool cardSlot_ = false;        // можливість розширення картою пам'яті
    std::wstring material_;        // матеріал корпусу: пластик, метал, скло
    bool stylus_ = false;          // підтримка стілуса
};
