#include "Phone.h"
#include "Text.h"
#include "ValidationError.h"
#include <algorithm>
#include <cwchar>

Phone::Phone(const std::wstring& os, const std::wstring& brand, const std::wstring& model, double price,
             double diagonal, const std::wstring& simType, int battery, int talkHours, int standbyHours)
    : Electronics(os, brand, model, price) {
    setDiagonal(diagonal);
    setSimType(simType);
    setBattery(battery);
    setTalkHours(talkHours);
    setStandbyHours(standbyHours);
}

const std::vector<std::wstring>& Phone::simTypes() {
    static const std::vector<std::wstring> list = {L"одна SIM", L"дві SIM", L"micro SIM", L"nano SIM"};
    return list;
}

void Phone::setDiagonal(const double inches) {
    if (!(inches >= 3 && inches <= 8)) throw ValidationError(L"Діагональ екрана", Text::money(inches));
    diagonal_ = inches;
}

void Phone::setSimType(const std::wstring& simType) {
    const auto& list = simTypes();
    if (std::find(list.begin(), list.end(), simType) == list.end()) throw ValidationError(L"Тип SIM-карти", simType);
    simType_ = simType;
}

void Phone::setBattery(const int mAh) {
    if (mAh < 1000 || mAh > 10000) throw ValidationError(L"Ємність батареї", std::to_wstring(mAh));
    battery_ = mAh;
}

void Phone::setTalkHours(const int hours) {
    if (hours < 1 || hours > 100) throw ValidationError(L"Час розмови", std::to_wstring(hours));
    talkHours_ = hours;
}

void Phone::setStandbyHours(const int hours) {
    if (hours < 10 || hours > 2000) throw ValidationError(L"Час очікування", std::to_wstring(hours));
    standbyHours_ = hours;
}

bool Phone::isSingleSim() const {
    return simType_ != L"дві SIM";            // micro SIM і nano SIM – це один слот певного формату
}

std::wstring Phone::details() const {
    wchar_t buf[128];
    swprintf(buf, 128, L"%.1f\", %d мА·год", diagonal_, battery_);
    return std::wstring(buf) + L", " + simType_;
}

std::wstring Phone::show() const {
    wchar_t d[16];
    swprintf(d, 16, L"%.1f", diagonal_);
    return Electronics::show() +
           L"Діагональ екрана: " + d + L"\"\r\n" +
           L"Тип SIM-карти: " + simType_ + L" (на одну SIM: " + yesNo(isSingleSim()) + L")\r\n" +
           L"Батарея: " + std::to_wstring(battery_) + L" мА·год, розмова до " + std::to_wstring(talkHours_) +
           L" год, очікування до " + std::to_wstring(standbyHours_) + L" год\r\n";
}

std::wstring Phone::serialize() const {
    wchar_t d[16];
    swprintf(d, 16, L"%.1f", diagonal_);
    return Electronics::serialize() + L"|" + d + L"|" + simType_ + L"|" + std::to_wstring(battery_) + L"|" +
           std::to_wstring(talkHours_) + L"|" + std::to_wstring(standbyHours_);
}

std::unique_ptr<Phone> Phone::parse(const std::vector<std::wstring>& p) {
    // P|код|ОС|бренд|модель|ціна|діагональ|SIM|батарея|розмова|очікування
    if (p.size() != 11) throw ValidationError(L"Рядок файлу (телефон)", Text::join(p, L"|"));
    auto phone = std::make_unique<Phone>(p[2], p[3], p[4], Text::toDouble(p[5], L"Ціна"),
                                         Text::toDouble(p[6], L"Діагональ екрана"), p[7],
                                         Text::toInt(p[8], L"Ємність батареї"), Text::toInt(p[9], L"Час розмови"),
                                         Text::toInt(p[10], L"Час очікування"));
    phone->setId(Text::toInt(p[1], L"Код товару"));
    return phone;
}
