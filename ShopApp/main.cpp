#include "MainWindow.h"
#include <commctrl.h>

// Точка входу віконної програми: створюємо головне вікно і запускаємо цикл повідомлень.
int WINAPI wWinMain(HINSTANCE inst, HINSTANCE, PWSTR, int show) {
    INITCOMMONCONTROLSEX icc = {sizeof(icc), ICC_LISTVIEW_CLASSES | ICC_BAR_CLASSES | ICC_STANDARD_CLASSES};
    InitCommonControlsEx(&icc);
    MainWindow window(L"shop.txt");
    if (!window.create(inst, show)) return 1;
    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        if (TranslateAcceleratorW(window.handle(), window.accelerators(), &msg)) continue;
        if (IsDialogMessageW(window.handle(), &msg)) continue;   // перехід між елементами клавішею Tab
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    return (int)msg.wParam;
}
