// AntelopeBinaryFile.h — робота з БІНАРНИМ файлом (ЛР4)
#ifndef ANTELOPE_BINARY_FILE_H
#define ANTELOPE_BINARY_FILE_H

#include "Antelope.h"
#include <string>

class AntelopeBinaryFile {
public:
    explicit AntelopeBinaryFile(const std::string& path);

    void appendOne(const Antelope& a) const;                       // зберегти один об'єкт (дописати в кінець)
    Antelope readOne(const int number) const;                      // прочитати один об'єкт за номером (1..count)
    void saveAll(const Antelope* items, const int count) const;    // зберегти весь масив (перезапис)
    int  readAll(Antelope* items, const int capacity) const;       // прочитати весь масив, повертає кількість
    int  count() const;                                            // скільки записів у файлі

private:
    // запис фіксованого розміру — щоб можна було перейти до N-го через seekg
    struct Record {
        char name[48];
        char group;
        char habitat[48];
        long population;
    };
    static Record   toRecord(const Antelope& a);
    static Antelope fromRecord(const Record& r);

    std::string path_;
};

#endif
