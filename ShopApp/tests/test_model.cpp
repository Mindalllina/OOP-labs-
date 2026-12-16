#include "../Shop.h"
#include "../Text.h"
#include "../ValidationError.h"
#include <cstdio>
static void pr(const char* t, const std::vector<const Electronics*>& v) {
    printf("%s:", t); for (auto* e : v) printf(" [%s %s]", Text::toUtf8(e->getBrand()).c_str(), Text::toUtf8(e->getModel()).c_str()); printf("\n");
}
int main() {
    Shop s; s.load(L"shop.txt");
    printf("items %d phones %d tablets %d laptops %d total %s\n", s.count(L""), s.count(L"Телефон"), s.count(L"Планшет"), s.count(L"Ноутбук"), Text::toUtf8(Text::money(s.totalValue())).c_str());
    pr("singleSim", s.singleSimPhones()); pr("stylus", s.tabletsWithStylus()); pr("wifi", s.laptopsWithWifi());
    pr("search 'APPLE'", s.search(L"APPLE", L"")); pr("search 'метал' tablets", s.search(L"метал", L"Планшет"));
    printf("%s", Text::toUtf8(s.find(3)->show()).c_str());
    int id = s.add(std::make_unique<Phone>(L"Android", L"Samsung", L"Galaxy S24", 35999, 6.2, L"одна SIM", 4000, 29, 550));
    auto c = s.find(id)->clone(); dynamic_cast<Phone*>(c.get())->setSimType(L"дві SIM"); c->setPrice(33999); s.replace(id, std::move(c));
    printf("edited: %s\n", Text::toUtf8(s.find(id)->serialize()).c_str());
    try { Phone p(L"Android", L"Nokia", L"X", 10, 6, L"одна SIM", 3000, 10, 100); } catch (const ValidationError& e) { printf("err %s = %s\n", Text::toUtf8(e.getField()).c_str(), Text::toUtf8(e.getValue()).c_str()); }
    try { auto c2 = s.find(1)->clone(); c2->setPrice(-5); } catch (const ValidationError& e) { printf("err %s = %s\n", Text::toUtf8(e.getField()).c_str(), Text::toUtf8(e.getValue()).c_str()); }
    s.remove(2); s.save(L"/tmp/shop2.txt"); Shop s2; s2.load(L"/tmp/shop2.txt"); printf("reloaded %d, modified %d\n", s2.count(L""), s2.isModified());
    FILE* f = fopen("/tmp/bad.txt", "w"); fprintf(f, "P|1|Android|Samsung|A|100|6|одна SIM|3000|10|100\n"); fclose(f);
    try { s2.load(L"/tmp/bad.txt"); } catch (const ValidationError& e) { printf("load err %s = %s; still %d items\n", Text::toUtf8(e.getField()).c_str(), Text::toUtf8(e.getValue()).c_str(), s2.count(L"")); }
}
