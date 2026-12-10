// FileOpenError.h — виняток: файл не вдалося відкрити
#ifndef FILE_OPEN_ERROR_H
#define FILE_OPEN_ERROR_H
class FileOpenError {
public:
    explicit FileOpenError(const bool forWriting) : forWriting_(forWriting) {}
    bool forWriting() const { return forWriting_; }
private:
    bool forWriting_;
};
#endif
