// RecordIndexError.h — виняток: неправильний номер запису (несе дані, не текст)
#ifndef RECORD_INDEX_ERROR_H
#define RECORD_INDEX_ERROR_H
class RecordIndexError {
public:
    RecordIndexError(const int index, const int count) : index_(index), count_(count) {}
    int index() const { return index_; }
    int count() const { return count_; }
private:
    int index_;
    int count_;
};
#endif
