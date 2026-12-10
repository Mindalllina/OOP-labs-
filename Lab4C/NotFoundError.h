// NotFoundError.h — виняток: студента з таким прізвищем у файлі немає
#ifndef NOT_FOUND_ERROR_H
#define NOT_FOUND_ERROR_H
#include <string>
class NotFoundError {
public:
    explicit NotFoundError(const std::string& name) : name_(name) {}
    const std::string& name() const { return name_; }
private:
    std::string name_;
};
#endif
