@echo off
chcp 65001 >nul
echo Збірка ShopApp...
windres app.rc -O coff -o app.res || goto :error
g++ -std=c++17 -O2 -Wall -municode -mwindows -static -o ShopApp.exe main.cpp MainWindow.cpp FormDialog.cpp Ui.cpp Shop.cpp Electronics.cpp Phone.cpp Tablet.cpp Laptop.cpp Text.cpp app.res -lcomctl32 -lcomdlg32 || goto :error
echo Готово: ShopApp.exe
exit /b 0
:error
echo Помилка збірки
exit /b 1
