#pragma once
#include "Electronics.h"

// Ноутбук – успадковується від класу Електроніка.
class Laptop : public Electronics {
public:
    Laptop(const std::wstring& os, const std::wstring& brand, const std::wstring& model, double price,
           const std::wstring& keyboard, bool speakers, bool microphone, bool audioJack,
           bool wifi, bool bluetooth, bool nfc);

    std::wstring getKeyboard() const { return keyboard_; }
    bool getSpeakers() const { return speakers_; }
    bool getMicrophone() const { return microphone_; }
    bool getAudioJack() const { return audioJack_; }
    bool getWifi() const { return wifi_; }
    bool getBluetooth() const { return bluetooth_; }
    bool getNfc() const { return nfc_; }

    void setKeyboard(const std::wstring& keyboard);
    void setAudio(bool speakers, bool microphone, bool audioJack);
    void setWireless(bool wifi, bool bluetooth, bool nfc);

    bool hasWifi() const { return wifi_; }       // перевірка можливості використання Wi-Fi

    std::wstring getType() const override { return L"Ноутбук"; }
    wchar_t typeTag() const override { return L'L'; }
    std::wstring details() const override;
    std::wstring show() const override;
    std::wstring serialize() const override;
    std::unique_ptr<Electronics> clone() const override { return std::make_unique<Laptop>(*this); }

    static std::unique_ptr<Laptop> parse(const std::vector<std::wstring>& parts);
    static const std::vector<std::wstring>& keyboards();

private:
    std::wstring keyboard_;        // стаціонарна, з підсвічуванням, з цифровим блоком
    bool speakers_ = false;        // аудіо: вбудовані динаміки
    bool microphone_ = false;      //        мікрофон
    bool audioJack_ = false;       //        роз'єм для навушників/мікрофона
    bool wifi_ = false;            // бездротовий зв'язок: Wi-Fi
    bool bluetooth_ = false;       //                      Bluetooth
    bool nfc_ = false;             //                      NFC
};
