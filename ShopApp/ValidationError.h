#pragma once
#include <stdexcept>
#include <string>

// Помилка введення даних. Як вимагає викладач, виключення несе ДАНІ
// (назву поля і хибне значення), а текст повідомлення формує інтерфейс.
class ValidationError : public std::exception {
public:
    ValidationError(const std::wstring& field, const std::wstring& value) : field_(field), value_(value) {}
    const std::wstring& getField() const { return field_; }
    const std::wstring& getValue() const { return value_; }
    const char* what() const noexcept override { return "ValidationError"; }
private:
    std::wstring field_;
    std::wstring value_;
};
