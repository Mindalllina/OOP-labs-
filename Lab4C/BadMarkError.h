// BadMarkError.h — виняток: бал поза межами 0..5
#ifndef BAD_MARK_ERROR_H
#define BAD_MARK_ERROR_H
class BadMarkError {
public:
    explicit BadMarkError(const float mark) : mark_(mark) {}
    float mark() const { return mark_; }
private:
    float mark_;
};
#endif
