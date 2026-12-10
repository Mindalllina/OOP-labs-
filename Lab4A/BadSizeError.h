// BadSizeError.h — виняток: неправильний розмір масиву
#ifndef BAD_SIZE_ERROR_H
#define BAD_SIZE_ERROR_H
class BadSizeError {
public:
    explicit BadSizeError(const int size) : size_(size) {}
    int size() const { return size_; }
private:
    int size_;
};
#endif
