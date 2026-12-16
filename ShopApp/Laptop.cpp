#include "Laptop.h"
#include "Text.h"
#include "ValidationError.h"
#include <algorithm>

Laptop::Laptop(const std::wstring& os, const std::wstring& brand, const std::wstring& model, double price,
               const std::wstring& keyboard, bool speakers, bool microphone, bool audioJack,
               bool wifi, bool bluetooth, bool nfc)
    : Electronics(os, brand, model, price) {
    setKeyboard(keyboard);
    setAudio(speakers, microphone, audioJack);
    setWireless(wifi, bluetooth, nfc);
}

const std::vector<std::wstring>& Laptop::keyboards() {
    static const std::vector<std::wstring> list = {L"стаціонарна", L"з підсвічуванням", L"з цифровим блоком"};
    return list;
}

void Laptop::setKeyboard(const std::wstring& keyboard) {
    const auto& list = keyboards();
    if (std::find(list.begin(), list.end(), keyboard) == list.end()) throw ValidationError(L"Тип клавіатури", keyboard);
    keyboard_ = keyboard;
}

void Laptop::setAudio(bool speakers, bool microphone, bool audioJack) {
    speakers_ = speakers;
    microphone_ = microphone;
    audioJack_ = audioJack;
}

void Laptop::setWireless(bool wifi, bool bluetooth, bool nfc) {
    wifi_ = wifi;
    bluetooth_ = bluetooth;
    nfc_ = nfc;
}

std::wstring Laptop::details() const {
    std::vector<std::wstring> wireless;
    if (wifi_) wireless.push_back(L"Wi-Fi");
    if (bluetooth_) wireless.push_back(L"Bluetooth");
    if (nfc_) wireless.push_back(L"NFC");
    return L"клавіатура " + keyboard_ + L", " + (wireless.empty() ? L"без бездротових модулів" : Text::join(wireless, L"/"));
}

std::wstring Laptop::show() const {
    return Electronics::show() +
           L"Тип клавіатури: " + keyboard_ + L"\r\n" +
           L"Аудіо: динаміки – " + yesNo(speakers_) + L", мікрофон – " + yesNo(microphone_) +
           L", роз'єм для навушників – " + yesNo(audioJack_) + L"\r\n" +
           L"Бездротовий зв'язок: Wi-Fi – " + yesNo(wifi_) + L", Bluetooth – " + yesNo(bluetooth_) +
           L", NFC – " + yesNo(nfc_) + L"\r\n";
}

std::wstring Laptop::serialize() const {
    return Electronics::serialize() + L"|" + keyboard_ + L"|" + flag(speakers_) + L"|" + flag(microphone_) + L"|" +
           flag(audioJack_) + L"|" + flag(wifi_) + L"|" + flag(bluetooth_) + L"|" + flag(nfc_);
}

std::unique_ptr<Laptop> Laptop::parse(const std::vector<std::wstring>& p) {
    // L|код|ОС|бренд|модель|ціна|клавіатура|динаміки|мікрофон|роз'єм|Wi-Fi|Bluetooth|NFC
    if (p.size() != 13) throw ValidationError(L"Рядок файлу (ноутбук)", Text::join(p, L"|"));
    auto laptop = std::make_unique<Laptop>(p[2], p[3], p[4], Text::toDouble(p[5], L"Ціна"), p[6],
                                           p[7] == L"1", p[8] == L"1", p[9] == L"1",
                                           p[10] == L"1", p[11] == L"1", p[12] == L"1");
    laptop->setId(Text::toInt(p[1], L"Код товару"));
    return laptop;
}
