// main.cpp — ЛР4А: текстові файли та динамічні масиви
#include "NumberArray.h"
#include <iostream>
#ifdef _WIN32
#include <windows.h>
#endif

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    const std::string path = "results.txt";
    try {
        int n;
        std::cout << "Скільки чисел? ";
        std::cin >> n;
        NumberArray arr(n);
        for (int i = 0; i < n; ++i) { std::cout << "Число " << i + 1 << ": "; std::cin >> arr.at(i); }

        arr.writeToFile(path);
        std::cout << "\nФайл після запису масиву:\n";
        NumberArray::printFile(path, std::cout);

        std::cout << "\nСума = " << arr.sum() << '\n';
        arr.appendSum(path);
        std::cout << "\nФайл після дозапису суми:\n";
        NumberArray::printFile(path, std::cout);
    }
    catch (const BadSizeError& e) {
        std::cout << "Помилка: розмір " << e.size() << " має бути більшим за 0\n";
    }
    catch (const FileOpenError&) {
        std::cout << "Помилка: не вдалося відкрити файл " << path << '\n';
    }
    return 0;
}
