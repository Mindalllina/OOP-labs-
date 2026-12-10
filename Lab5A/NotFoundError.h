// NotFoundError.h — виняток: ключа в телефонній книжці немає
#ifndef NOT_FOUND_ERROR_H
#define NOT_FOUND_ERROR_H
#include "Name.h"
class NotFoundError {
public:
    explicit NotFoundError(const Name& name) : name_(name) {}
    const Name& name() const { return name_; }
private:
    Name name_;
};
#endif
