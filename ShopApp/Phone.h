#pragma once
#include "Electronics.h"

// Телефон – успадковується від класу Електроніка.
class Phone : public Electronics {
public:
    Phone(const std::wstring& os, const std::wstring& brand, const std::wstring& model, double price,
          double diagonal, const std::wstring& simType, int battery, int talkHours, int standbyHours);

    double getDiagonal() const { return diagonal_; }
    std::wstring getSimType() const { return simType_; }
    int getBattery() const { return battery_; }
    int getTalkHours() const { return talkHours_; }
    int getStandbyHours() const { return standbyHours_; }

    void setDiagonal(double inches);
    void setSimType(const std::wstring& simType);
    void setBattery(int mAh);
    void setTalkHours(int hours);
    void setStandbyHours(int hours);

    bool isSingleSim() const;                     // перевірка: телефон на одну SIM-карту

    std::wstring getType() const override { return L"Телефон"; }
    wchar_t typeTag() const override { return L'P'; }
    std::wstring details() const override;
    std::wstring show() const override;
    std::wstring serialize() const override;
    std::unique_ptr<Electronics> clone() const override { return std::make_unique<Phone>(*this); }

    static std::unique_ptr<Phone> parse(const std::vector<std::wstring>& parts);
    static const std::vector<std::wstring>& simTypes();

private:
    double diagonal_ = 0;          // діагональ екрана, дюйми
    std::wstring simType_;         // одна SIM, дві SIM, micro SIM, nano SIM
    int battery_ = 0;              // ємність батареї, мА·год
    int talkHours_ = 0;            // тривалість роботи в режимі розмови, год
    int standbyHours_ = 0;         // тривалість роботи в режимі очікування, год
};
