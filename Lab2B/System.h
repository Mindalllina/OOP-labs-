// System.h — ЛР2Б: три логічні умови
#ifndef SYSTEM_H
#define SYSTEM_H

class System {
private:
    bool condition1_, condition2_, condition3_;
public:
    System(bool c1, bool c2, bool c3);
    bool operator&&(const System& other) const;                   // метод класу
    friend bool operator||(const System& a, const System& b);     // дружня
    System& operator!();                                          // метод: інвертує condition3
    void show(const char* name) const;
};
#endif
