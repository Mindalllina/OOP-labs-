// AntelopeBinaryFile.cpp
#include "AntelopeBinaryFile.h"
#include "FileOpenError.h"
#include "FileReadError.h"
#include "RecordIndexError.h"
#include <fstream>
#include <cstring>

AntelopeBinaryFile::AntelopeBinaryFile(const std::string& path) : path_(path) {}

AntelopeBinaryFile::Record AntelopeBinaryFile::toRecord(const Antelope& a) {
    Record r;
    std::memset(&r, 0, sizeof(r));
    std::strncpy(r.name, a.getName().c_str(), sizeof(r.name) - 1);
    std::strncpy(r.habitat, a.getHabitat().c_str(), sizeof(r.habitat) - 1);
    r.group = a.getGroup();
    r.population = a.getPopulation();
    return r;
}

Antelope AntelopeBinaryFile::fromRecord(const Record& r) {
    return Antelope(r.name, r.group, r.habitat, r.population);
}

void AntelopeBinaryFile::appendOne(const Antelope& a) const {
    std::ofstream out(path_, std::ios::binary | std::ios::app);
    if (!out) throw FileOpenError(true);
    Record r = toRecord(a);
    out.write(reinterpret_cast<const char*>(&r), sizeof(r));
}

int AntelopeBinaryFile::count() const {
    std::ifstream in(path_, std::ios::binary | std::ios::ate);   // ate — одразу в кінець
    if (!in) return 0;                                            // файлу ще немає — 0 записів
    return static_cast<int>(in.tellg() / static_cast<std::streamoff>(sizeof(Record)));
}

Antelope AntelopeBinaryFile::readOne(const int number) const {
    int total = count();
    if (number < 1 || number > total) throw RecordIndexError(number, total);

    std::ifstream in(path_, std::ios::binary);
    if (!in) throw FileOpenError(false);
    in.seekg(static_cast<std::streamoff>(number - 1) * sizeof(Record));   // перехід до N-го запису
    Record r;
    if (!in.read(reinterpret_cast<char*>(&r), sizeof(r))) throw FileReadError();
    return fromRecord(r);
}

void AntelopeBinaryFile::saveAll(const Antelope* items, const int count) const {
    std::ofstream out(path_, std::ios::binary | std::ios::trunc);
    if (!out) throw FileOpenError(true);
    for (const Antelope* p = items; p < items + count; ++p) {
        Record r = toRecord(*p);
        out.write(reinterpret_cast<const char*>(&r), sizeof(r));
    }
}

int AntelopeBinaryFile::readAll(Antelope* items, const int capacity) const {
    std::ifstream in(path_, std::ios::binary);
    if (!in) throw FileOpenError(false);
    Record r;
    int n = 0;
    while (n < capacity && in.read(reinterpret_cast<char*>(&r), sizeof(r))) {
        *(items + n) = fromRecord(r);
        ++n;
    }
    return n;
}
