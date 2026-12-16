#include "MainWindow.h"
#include "Text.h"
#include "Ui.h"
#include "ValidationError.h"
#include <commctrl.h>
#include <commdlg.h>
#include <cwchar>

namespace {
enum Ids {
    ID_NEW = 100, ID_OPEN, ID_SAVE, ID_SAVEAS, ID_EXIT,
    ID_ADD_PHONE = 200, ID_ADD_TABLET, ID_ADD_LAPTOP, ID_EDIT, ID_DELETE,
    ID_Q_SIM = 300, ID_Q_STYLUS, ID_Q_WIFI, ID_Q_ALL,
    ID_ABOUT = 400,
    ID_SEARCH = 500, ID_TYPE, ID_TABLE, ID_RESET, ID_SAVE_BTN
};
const int BTN_IDS[6] = {ID_ADD_PHONE, ID_ADD_TABLET, ID_ADD_LAPTOP, ID_EDIT, ID_DELETE, ID_SAVE_BTN};
const wchar_t* BTN_TEXT[6] = {L"+ Телефон", L"+ Планшет", L"+ Ноутбук", L"Редагувати", L"Видалити", L"Зберегти"};
const wchar_t* TYPES[4] = {L"Усі типи", L"Телефон", L"Планшет", L"Ноутбук"};
const wchar_t* DATA_FILTER = L"Дані магазину (*.txt)\0*.txt\0Усі файли\0*.*\0";

void addColumn(HWND list, int index, const wchar_t* title, int width, bool right = false) {
    LVCOLUMNW c = {};
    c.mask = LVCF_TEXT | LVCF_WIDTH | LVCF_FMT;
    c.pszText = (LPWSTR)title;
    c.cx = width;
    c.fmt = right ? LVCFMT_RIGHT : LVCFMT_LEFT;
    ListView_InsertColumn(list, index, &c);
}

void setRow(HWND list, int row, int id, const std::vector<std::wstring>& cells) {
    LVITEMW it = {};
    it.mask = LVIF_TEXT | LVIF_PARAM;
    it.iItem = row;
    it.lParam = id;
    it.pszText = (LPWSTR)cells[0].c_str();
    ListView_InsertItem(list, &it);
    for (size_t c = 1; c < cells.size(); ++c) ListView_SetItemText(list, row, (int)c, (LPWSTR)cells[c].c_str());
}

std::wstring oneDecimal(double v) {
    wchar_t buf[32];
    swprintf(buf, 32, L"%.1f", v);
    return buf;
}
}

MainWindow::MainWindow(const std::wstring& dataFile) : file_(dataFile) {}

bool MainWindow::create(HINSTANCE inst, int show) {
    WNDCLASSW wc = {};
    wc.lpfnWndProc = windowProc;
    wc.hInstance = inst;
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.hIcon = LoadIcon(nullptr, IDI_APPLICATION);
    wc.hbrBackground = (HBRUSH)(COLOR_BTNFACE + 1);
    wc.lpszClassName = L"ShopMainWindow";
    RegisterClassW(&wc);
    hwnd_ = CreateWindowExW(0, L"ShopMainWindow", L"Магазин електроніки", WS_OVERLAPPEDWINDOW,
                            CW_USEDEFAULT, CW_USEDEFAULT, 1150, 720, nullptr, nullptr, inst, this);
    if (!hwnd_) return false;

    ACCEL keys[] = {{FCONTROL | FVIRTKEY, 'S', ID_SAVE}, {FCONTROL | FVIRTKEY, 'O', ID_OPEN},
                    {FCONTROL | FVIRTKEY, '1', ID_ADD_PHONE}, {FCONTROL | FVIRTKEY, '2', ID_ADD_TABLET},
                    {FCONTROL | FVIRTKEY, '3', ID_ADD_LAPTOP}, {FVIRTKEY, VK_DELETE, ID_DELETE},
                    {FVIRTKEY, VK_F2, ID_EDIT}};
    accel_ = CreateAcceleratorTableW(keys, 7);

    try {
        if (GetFileAttributesW(file_.c_str()) != INVALID_FILE_ATTRIBUTES) shop_.load(file_);
    } catch (const ValidationError& e) {
        Ui::error(hwnd_, L"Не вдалося прочитати файл даних.\n" + describe(e));
    }
    refreshTable();
    ShowWindow(hwnd_, show);
    return true;
}

LRESULT CALLBACK MainWindow::windowProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == WM_NCCREATE) {
        MainWindow* w = (MainWindow*)((CREATESTRUCTW*)lp)->lpCreateParams;
        w->hwnd_ = hwnd;
        SetWindowLongPtrW(hwnd, GWLP_USERDATA, (LONG_PTR)w);
    }
    MainWindow* self = (MainWindow*)GetWindowLongPtrW(hwnd, GWLP_USERDATA);
    return self ? self->handle(msg, wp, lp) : DefWindowProcW(hwnd, msg, wp, lp);
}

LRESULT MainWindow::handle(UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
    case WM_CREATE:
        createMenu();
        createControls();
        return 0;
    case WM_SIZE:
        SendMessageW(status_, WM_SIZE, 0, 0);
        layout(LOWORD(lp), HIWORD(lp));
        return 0;
    case WM_GETMINMAXINFO:
        ((MINMAXINFO*)lp)->ptMinTrackSize = {950, 600};
        return 0;
    case WM_COMMAND:
        onCommand(LOWORD(wp), HIWORD(wp));
        return 0;
    case WM_NOTIFY:
        onNotify((NMHDR*)lp);
        return 0;
    case WM_CLOSE:
        if (confirmDiscard()) DestroyWindow(hwnd_);
        return 0;
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(hwnd_, msg, wp, lp);
}

void MainWindow::createMenu() {
    HMENU bar = CreateMenu(), file = CreatePopupMenu(), goods = CreatePopupMenu(), query = CreatePopupMenu(),
          help = CreatePopupMenu();
    AppendMenuW(file, MF_STRING, ID_NEW, L"Новий список");
    AppendMenuW(file, MF_STRING, ID_OPEN, L"Відкрити...\tCtrl+O");
    AppendMenuW(file, MF_STRING, ID_SAVE, L"Зберегти\tCtrl+S");
    AppendMenuW(file, MF_STRING, ID_SAVEAS, L"Зберегти як...");
    AppendMenuW(file, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(file, MF_STRING, ID_EXIT, L"Вихід");
    AppendMenuW(goods, MF_STRING, ID_ADD_PHONE, L"Додати телефон...\tCtrl+1");
    AppendMenuW(goods, MF_STRING, ID_ADD_TABLET, L"Додати планшет...\tCtrl+2");
    AppendMenuW(goods, MF_STRING, ID_ADD_LAPTOP, L"Додати ноутбук...\tCtrl+3");
    AppendMenuW(goods, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(goods, MF_STRING, ID_EDIT, L"Редагувати...\tF2");
    AppendMenuW(goods, MF_STRING, ID_DELETE, L"Видалити\tDel");
    AppendMenuW(query, MF_STRING, ID_Q_SIM, L"Телефони на одну SIM-карту");
    AppendMenuW(query, MF_STRING, ID_Q_STYLUS, L"Планшети з підтримкою стілуса");
    AppendMenuW(query, MF_STRING, ID_Q_WIFI, L"Ноутбуки з Wi-Fi");
    AppendMenuW(query, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(query, MF_STRING, ID_Q_ALL, L"Показати всі товари");
    AppendMenuW(help, MF_STRING, ID_ABOUT, L"Про програму");
    AppendMenuW(bar, MF_POPUP, (UINT_PTR)file, L"Файл");
    AppendMenuW(bar, MF_POPUP, (UINT_PTR)goods, L"Товари");
    AppendMenuW(bar, MF_POPUP, (UINT_PTR)query, L"Запити");
    AppendMenuW(bar, MF_POPUP, (UINT_PTR)help, L"Довідка");
    SetMenu(hwnd_, bar);
}

void MainWindow::createControls() {
    searchLabel_ = Ui::label(hwnd_, L"Пошук:", 0, 0, 10, 10);
    search_ = CreateWindowExW(WS_EX_CLIENTEDGE, L"EDIT", L"", WS_CHILD | WS_VISIBLE | WS_TABSTOP | ES_AUTOHSCROLL,
                              0, 0, 10, 10, hwnd_, (HMENU)ID_SEARCH, nullptr, nullptr);
    Ui::setFont(search_);
    typeLabel_ = Ui::label(hwnd_, L"Тип:", 0, 0, 10, 10);
    type_ = CreateWindowExW(0, L"COMBOBOX", L"", WS_CHILD | WS_VISIBLE | WS_TABSTOP | CBS_DROPDOWNLIST | WS_VSCROLL,
                            0, 0, 10, 200, hwnd_, (HMENU)ID_TYPE, nullptr, nullptr);
    for (const wchar_t* t : TYPES) SendMessageW(type_, CB_ADDSTRING, 0, (LPARAM)t);
    SendMessageW(type_, CB_SETCURSEL, 0, 0);
    Ui::setFont(type_);
    reset_ = Ui::button(hwnd_, L"Скинути", ID_RESET);
    for (int i = 0; i < 6; ++i) buttons_[i] = Ui::button(hwnd_, BTN_TEXT[i], BTN_IDS[i]);

    tableLabel_ = Ui::label(hwnd_, L"", 0, 0, 10, 10);
    table_ = CreateWindowExW(WS_EX_CLIENTEDGE, WC_LISTVIEWW, L"",
                             WS_CHILD | WS_VISIBLE | WS_TABSTOP | LVS_REPORT | LVS_SINGLESEL | LVS_SHOWSELALWAYS,
                             0, 0, 10, 10, hwnd_, (HMENU)ID_TABLE, nullptr, nullptr);
    ListView_SetExtendedListViewStyle(table_, LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES | LVS_EX_DOUBLEBUFFER);
    Ui::setFont(table_);
    addColumn(table_, 0, L"Код", 50, true);
    addColumn(table_, 1, L"Тип", 90);
    addColumn(table_, 2, L"Бренд", 90);
    addColumn(table_, 3, L"Модель", 190);
    addColumn(table_, 4, L"ОС", 80);
    addColumn(table_, 5, L"Ціна, грн", 100, true);
    addColumn(table_, 6, L"Характеристики", 420);

    detailsLabel_ = Ui::label(hwnd_, L"Детальна інформація про обраний товар:", 0, 0, 10, 10);
    details_ = CreateWindowExW(WS_EX_CLIENTEDGE, L"EDIT", L"",
                               WS_CHILD | WS_VISIBLE | ES_MULTILINE | ES_READONLY | WS_VSCROLL,
                               0, 0, 10, 10, hwnd_, nullptr, nullptr, nullptr);
    Ui::setFont(details_);

    status_ = CreateWindowExW(0, STATUSCLASSNAMEW, L"", WS_CHILD | WS_VISIBLE | SBARS_SIZEGRIP, 0, 0, 0, 0,
                              hwnd_, nullptr, nullptr, nullptr);
    Ui::setFont(status_);
}

void MainWindow::layout(int w, int h) {
    RECT sr; GetWindowRect(status_, &sr);
    h -= sr.bottom - sr.top;
    const int m = 10, bh = 30, bw = 112;
    // верхній рядок: пошук, фільтр за типом, скидання
    MoveWindow(searchLabel_, m, m + 5, 55, 22, TRUE);
    MoveWindow(search_, m + 58, m + 1, 260, 26, TRUE);
    MoveWindow(typeLabel_, m + 335, m + 5, 35, 22, TRUE);
    MoveWindow(type_, m + 372, m + 1, 150, 200, TRUE);
    MoveWindow(reset_, m + 532, m, 100, 28, TRUE);
    // другий рядок: кнопки дій
    int y = m + 40;
    for (int i = 0; i < 6; ++i) MoveWindow(buttons_[i], m + i * (bw + 6) + (i >= 3 ? 20 : 0) + (i == 5 ? 20 : 0), y, bw, bh, TRUE);
    // таблиця і панель деталей
    int top = y + bh + 10, detailsH = 150;
    MoveWindow(tableLabel_, m, top, w - 2 * m, 22, TRUE);
    MoveWindow(table_, m, top + 24, w - 2 * m, h - top - 24 - detailsH - 34 - m, TRUE);
    int dy = h - detailsH - m - 26;
    MoveWindow(detailsLabel_, m, dy, w - 2 * m, 22, TRUE);
    MoveWindow(details_, m, dy + 24, w - 2 * m, detailsH, TRUE);
}

void MainWindow::onCommand(int id, int code) {
    switch (id) {
    case ID_SEARCH:
        if (code == EN_CHANGE) { mode_ = Mode::All; refreshTable(); }
        break;
    case ID_TYPE:
        if (code == CBN_SELCHANGE) { mode_ = Mode::All; refreshTable(); }
        break;
    case ID_RESET:
    case ID_Q_ALL:
        SetWindowTextW(search_, L"");
        SendMessageW(type_, CB_SETCURSEL, 0, 0);
        runQuery(Mode::All);
        break;
    case ID_NEW: newFile(); break;
    case ID_OPEN: openFile(); break;
    case ID_SAVE: case ID_SAVE_BTN: saveFile(false); break;
    case ID_SAVEAS: saveFile(true); break;
    case ID_EXIT: SendMessageW(hwnd_, WM_CLOSE, 0, 0); break;
    case ID_ADD_PHONE: addItem(L'P'); break;
    case ID_ADD_TABLET: addItem(L'T'); break;
    case ID_ADD_LAPTOP: addItem(L'L'); break;
    case ID_EDIT: editItem(); break;
    case ID_DELETE: deleteItem(); break;
    case ID_Q_SIM: runQuery(Mode::SingleSim); break;
    case ID_Q_STYLUS: runQuery(Mode::Stylus); break;
    case ID_Q_WIFI: runQuery(Mode::Wifi); break;
    case ID_ABOUT:
        Ui::info(hwnd_, L"Про програму",
                 L"Магазин електроніки\nКурсова робота з ООП, варіант 1\n"
                 L"Бублик Е. Ю., група КН-1225а, НТУ «ХПІ», 2026\n\n"
                 L"Ієрархія класів: Електроніка → Телефон, Планшет, Ноутбук.\n"
                 L"Дані зберігаються у текстовому файлі (UTF-8).\n"
                 L"Ctrl+1/2/3 – додати телефон/планшет/ноутбук, F2 – редагувати, Del – видалити, Ctrl+S – зберегти.");
        break;
    }
}

void MainWindow::onNotify(NMHDR* nm) {
    if (nm->idFrom != ID_TABLE) return;
    if (nm->code == LVN_ITEMCHANGED) {
        NMLISTVIEW* lv = (NMLISTVIEW*)nm;
        if ((lv->uChanged & LVIF_STATE) && ((lv->uNewState ^ lv->uOldState) & LVIS_SELECTED)) refreshDetails();
    }
    if (nm->code == NM_DBLCLK) editItem();
}

// ---------- таблиця ----------
std::wstring MainWindow::typeFilter() const {
    int sel = (int)SendMessageW(type_, CB_GETCURSEL, 0, 0);
    return sel <= 0 ? L"" : TYPES[sel];
}

void MainWindow::runQuery(Mode mode) {
    mode_ = mode;
    refreshTable();
}

void MainWindow::refreshTable() {
    int keep = selectedId();
    std::vector<const Electronics*> rows;
    std::wstring title;
    switch (mode_) {        // що показувати: результат пошуку або одного з запитів варіанта
    case Mode::SingleSim: rows = shop_.singleSimPhones(); title = L"Запит: телефони на одну SIM-карту"; break;
    case Mode::Stylus: rows = shop_.tabletsWithStylus(); title = L"Запит: планшети з підтримкою стілуса"; break;
    case Mode::Wifi: rows = shop_.laptopsWithWifi(); title = L"Запит: ноутбуки з можливістю використання Wi-Fi"; break;
    case Mode::All:
        rows = shop_.search(Ui::getText(search_), typeFilter());
        title = rows.size() == shop_.getItems().size() ? L"Усі товари" : L"Результат пошуку";
        break;
    }
    SetWindowTextW(tableLabel_, (title + L" (знайдено: " + std::to_wstring(rows.size()) + L")").c_str());

    SendMessageW(table_, WM_SETREDRAW, FALSE, 0);
    ListView_DeleteAllItems(table_);
    int row = 0;
    for (const Electronics* e : rows)     // поліморфізм: details() викликається для конкретного типу
        setRow(table_, row++, e->getId(),
               {std::to_wstring(e->getId()), e->getType(), e->getBrand(), e->getModel(), e->getOs(),
                Text::money(e->getPrice()), e->details()});
    SendMessageW(table_, WM_SETREDRAW, TRUE, 0);
    selectById(keep);
    refreshDetails();
    refreshStatus();
}

void MainWindow::refreshDetails() {
    const Electronics* e = shop_.find(selectedId());
    SetWindowTextW(details_, e ? e->show().c_str() : L"Оберіть товар у таблиці.");
}

void MainWindow::refreshStatus() {
    std::wstring s = L"  Файл: " + file_ + (shop_.isModified() ? L" (є незбережені зміни)" : L"") +
                     L"   |   Товарів: " + std::to_wstring(shop_.count(L"")) +
                     L" (телефонів " + std::to_wstring(shop_.count(L"Телефон")) +
                     L", планшетів " + std::to_wstring(shop_.count(L"Планшет")) +
                     L", ноутбуків " + std::to_wstring(shop_.count(L"Ноутбук")) + L")" +
                     L"   |   Загальна вартість: " + Text::money(shop_.totalValue()) + L" грн";
    SetWindowTextW(status_, s.c_str());
    std::wstring title = L"Магазин електроніки – " + file_ + (shop_.isModified() ? L" *" : L"");
    SetWindowTextW(hwnd_, title.c_str());
}

int MainWindow::selectedId() const {
    int row = ListView_GetNextItem(table_, -1, LVNI_SELECTED);
    if (row < 0) return -1;
    LVITEMW it = {};
    it.mask = LVIF_PARAM;
    it.iItem = row;
    ListView_GetItem(table_, &it);
    return (int)it.lParam;
}

void MainWindow::selectById(int id) {
    LVFINDINFOW f = {};
    f.flags = LVFI_PARAM;
    f.lParam = id;
    int row = ListView_FindItem(table_, -1, &f);
    if (row >= 0) {
        ListView_SetItemState(table_, row, LVIS_SELECTED | LVIS_FOCUSED, LVIS_SELECTED | LVIS_FOCUSED);
        ListView_EnsureVisible(table_, row, FALSE);
    }
}

std::wstring MainWindow::describe(const ValidationError& e) const {
    return L"Некоректне значення поля «" + e.getField() + L"»: «" + e.getValue() + L"».";
}

// ---------- форми введення ----------
// Поля форми: спочатку спільні для всіх (клас Electronics), далі – свої для кожного типу.
std::vector<FormField> MainWindow::fieldsFor(wchar_t tag, const Electronics* item) const {
    std::vector<FormField> f = {
        {L"Операційна система", item ? item->getOs() : (tag == L'L' ? L"Windows" : L"Android"), Electronics::osList()},
        {L"Бренд", item ? item->getBrand() : L"Samsung", Electronics::brandList()},
        {L"Модель", item ? item->getModel() : L"", {}},
        {L"Ціна, грн", item ? Text::money(item->getPrice()) : L"", {}}};
    if (tag == L'P') {
        const Phone* p = dynamic_cast<const Phone*>(item);
        f.push_back({L"Діагональ екрана, \"", p ? oneDecimal(p->getDiagonal()) : L"6.1", {}});
        f.push_back({L"Тип SIM-карти", p ? p->getSimType() : L"одна SIM", Phone::simTypes()});
        f.push_back({L"Батарея, мА·год", p ? std::to_wstring(p->getBattery()) : L"4000", {}});
        f.push_back({L"Розмова, год", p ? std::to_wstring(p->getTalkHours()) : L"20", {}});
        f.push_back({L"Очікування, год", p ? std::to_wstring(p->getStandbyHours()) : L"400", {}});
    } else if (tag == L'T') {
        const Tablet* t = dynamic_cast<const Tablet*>(item);
        f.push_back({L"Пам'ять, ГБ", t ? std::to_wstring(t->getMemoryGb()) : L"64", {}});
        f.push_back({L"Карта пам'яті", t && t->getCardSlot() ? L"1" : L"0", {}, true});
        f.push_back({L"Матеріал корпусу", t ? t->getMaterial() : L"пластик", Tablet::materials()});
        f.push_back({L"Підтримка стілуса", t && t->getStylus() ? L"1" : L"0", {}, true});
    } else {
        const Laptop* l = dynamic_cast<const Laptop*>(item);
        f.push_back({L"Тип клавіатури", l ? l->getKeyboard() : L"стаціонарна", Laptop::keyboards()});
        f.push_back({L"Вбудовані динаміки", !l || l->getSpeakers() ? L"1" : L"0", {}, true});
        f.push_back({L"Мікрофон", !l || l->getMicrophone() ? L"1" : L"0", {}, true});
        f.push_back({L"Аудіороз'єм", !l || l->getAudioJack() ? L"1" : L"0", {}, true});
        f.push_back({L"Wi-Fi", !l || l->getWifi() ? L"1" : L"0", {}, true});
        f.push_back({L"Bluetooth", !l || l->getBluetooth() ? L"1" : L"0", {}, true});
        f.push_back({L"NFC", l && l->getNfc() ? L"1" : L"0", {}, true});
    }
    return f;
}

// Додавання: створюємо новий об'єкт потрібного класу через конструктор з параметрами.
std::unique_ptr<Electronics> MainWindow::build(wchar_t tag, const std::vector<std::wstring>& v) const {
    double price = Text::toDouble(v[3], L"Ціна");
    if (tag == L'P')
        return std::make_unique<Phone>(v[0], v[1], v[2], price, Text::toDouble(v[4], L"Діагональ екрана"), v[5],
                                       Text::toInt(v[6], L"Ємність батареї"), Text::toInt(v[7], L"Час розмови"),
                                       Text::toInt(v[8], L"Час очікування"));
    if (tag == L'T')
        return std::make_unique<Tablet>(v[0], v[1], v[2], price, Text::toInt(v[4], L"Вбудована пам'ять"),
                                        v[5] == L"1", v[6], v[7] == L"1");
    return std::make_unique<Laptop>(v[0], v[1], v[2], price, v[4], v[5] == L"1", v[6] == L"1", v[7] == L"1",
                                    v[8] == L"1", v[9] == L"1", v[10] == L"1");
}

// Зміна: значення записуються в копію товару через сетери (кожен сетер перевіряє дані).
void MainWindow::apply(Electronics& item, const std::vector<std::wstring>& v) const {
    item.setOs(v[0]);
    item.setBrand(v[1]);
    item.setModel(v[2]);
    item.setPrice(Text::toDouble(v[3], L"Ціна"));
    if (Phone* p = dynamic_cast<Phone*>(&item)) {
        p->setDiagonal(Text::toDouble(v[4], L"Діагональ екрана"));
        p->setSimType(v[5]);
        p->setBattery(Text::toInt(v[6], L"Ємність батареї"));
        p->setTalkHours(Text::toInt(v[7], L"Час розмови"));
        p->setStandbyHours(Text::toInt(v[8], L"Час очікування"));
    } else if (Tablet* t = dynamic_cast<Tablet*>(&item)) {
        t->setMemoryGb(Text::toInt(v[4], L"Вбудована пам'ять"));
        t->setCardSlot(v[5] == L"1");
        t->setMaterial(v[6]);
        t->setStylus(v[7] == L"1");
    } else if (Laptop* l = dynamic_cast<Laptop*>(&item)) {
        l->setKeyboard(v[4]);
        l->setAudio(v[5] == L"1", v[6] == L"1", v[7] == L"1");
        l->setWireless(v[8] == L"1", v[9] == L"1", v[10] == L"1");
    }
}

// ---------- дії з товарами ----------
void MainWindow::addItem(wchar_t tag) {
    const wchar_t* names[] = {L"Новий телефон", L"Новий планшет", L"Новий ноутбук"};
    int newId = -1;
    FormDialog dlg(names[tag == L'P' ? 0 : tag == L'T' ? 1 : 2], fieldsFor(tag, nullptr),
                   [&](const std::vector<std::wstring>& v) {
                       try {
                           newId = shop_.add(build(tag, v));
                           return true;
                       } catch (const ValidationError& e) { Ui::error(hwnd_, describe(e)); return false; }
                   });
    if (dlg.show(hwnd_)) {
        SetWindowTextW(search_, L"");
        SendMessageW(type_, CB_SETCURSEL, 0, 0);
        mode_ = Mode::All;
        refreshTable();
        selectById(newId);
    }
}

void MainWindow::editItem() {
    const Electronics* item = shop_.find(selectedId());
    if (!item) { Ui::error(hwnd_, L"Спочатку оберіть товар у таблиці."); return; }
    int id = item->getId();
    FormDialog dlg(L"Редагування: " + item->getType() + L" " + item->getBrand() + L" " + item->getModel(),
                   fieldsFor(item->typeTag(), item), [&](const std::vector<std::wstring>& v) {
                       try {
                           auto copy = shop_.find(id)->clone();   // змінюємо копію: при помилці оригінал не псується
                           apply(*copy, v);
                           shop_.replace(id, std::move(copy));
                           return true;
                       } catch (const ValidationError& e) { Ui::error(hwnd_, describe(e)); return false; }
                   });
    if (dlg.show(hwnd_)) refreshTable();
}

void MainWindow::deleteItem() {
    const Electronics* item = shop_.find(selectedId());
    if (!item) { Ui::error(hwnd_, L"Спочатку оберіть товар у таблиці."); return; }
    std::wstring q = L"Видалити товар «" + item->getType() + L" " + item->getBrand() + L" " + item->getModel() + L"»?";
    if (MessageBoxW(hwnd_, q.c_str(), L"Підтвердження", MB_YESNO | MB_ICONQUESTION) == IDYES) {
        shop_.remove(item->getId());
        refreshTable();
    }
}

// ---------- файли ----------
bool MainWindow::chooseFile(bool save, std::wstring& path) {
    wchar_t buf[MAX_PATH] = {};
    wcsncpy(buf, path.c_str(), MAX_PATH - 1);
    OPENFILENAMEW ofn = {};
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = hwnd_;
    ofn.lpstrFilter = DATA_FILTER;
    ofn.lpstrFile = buf;
    ofn.nMaxFile = MAX_PATH;
    ofn.lpstrDefExt = L"txt";
    ofn.Flags = save ? OFN_OVERWRITEPROMPT | OFN_PATHMUSTEXIST : OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST;
    if (!(save ? GetSaveFileNameW(&ofn) : GetOpenFileNameW(&ofn))) return false;
    path = buf;
    return true;
}

bool MainWindow::confirmDiscard() {
    if (!shop_.isModified()) return true;
    int r = MessageBoxW(hwnd_, L"Є незбережені зміни. Зберегти їх?", L"Збереження", MB_YESNOCANCEL | MB_ICONQUESTION);
    if (r == IDCANCEL) return false;
    return r == IDNO || saveFile(false);
}

void MainWindow::newFile() {
    if (!confirmDiscard()) return;
    shop_.clear();
    file_ = L"shop_new.txt";
    runQuery(Mode::All);
}

void MainWindow::openFile() {
    if (!confirmDiscard()) return;
    std::wstring path = file_;
    if (!chooseFile(false, path)) return;
    try {
        shop_.load(path);
        file_ = path;
        SetWindowTextW(search_, L"");
        runQuery(Mode::All);
    } catch (const ValidationError& e) {
        Ui::error(hwnd_, L"Файл не відкрито, поточні дані не змінено.\n" + describe(e));
    }
}

bool MainWindow::saveFile(bool askName) {
    std::wstring path = file_;
    if (askName && !chooseFile(true, path)) return false;
    try {
        shop_.save(path);
        file_ = path;
        refreshStatus();
        return true;
    } catch (const ValidationError& e) {
        Ui::error(hwnd_, L"Не вдалося зберегти.\n" + describe(e));
        return false;
    }
}
