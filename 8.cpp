#include <iostream>
#include <list>
#include <fstream>
#include <memory>
#include <string>
#include <algorithm>
#include <limits>
#include <iomanip>
#define NOMINMAX
#include <Windows.h>
#pragma execution_character_set("utf-8")
using namespace std;
class Item {
protected:
    string name;
    string category;
    int quantity;
public:
    Item(string name, string category, int quantity)
        : name(move(name)), category(move(category)),
        quantity(quantity) {
    }
    virtual ~Item() = default;
    const string& getName() const { return name; }
    const string& getCategory() const { return category; }
    int getQuantity() const { return quantity; }
    void setName(const string& v) { name = v; }
    void setCategory(const string& v) { category = v; }
    void setQuantity(int v) { quantity = v; }
    virtual string getType() const = 0;
    bool takeOne() {
        if (quantity > 0) { --quantity; return true; }
        return false;
    }
    void addUnits(int n) { if (n > 0) quantity += n; }
    virtual void print() const {
        cout << "  " << left
            << setw(22) << name
            << setw(16) << category
            << setw(12) << quantity << "\n";
    }
};
class Pelmeni : public Item {
public:
    Pelmeni(string n, int q)
        : Item(move(n), "Пельмени", q) {
    }
    string getType() const override { return "Пельмени"; }
};
class Kotlety : public Item {
public:
    Kotlety(string n, int q)
        : Item(move(n), "Котлеты", q) {
    }
    string getType() const override { return "Котлеты"; }
};
class Vareniki : public Item {
public:
    Vareniki(string n, int q)
        : Item(move(n), "Вареники", q) {
    }
    string getType() const override { return "Вареники"; }
};
class IceCream : public Item {
public:
    IceCream(string n, int q)
        : Item(move(n), "Мороженое", q) {
    }
    string getType() const override { return "Мороженое"; }
};
template <typename T>
class Warehouse {
private:
    list<shared_ptr<T>> items;
public:
    void add(const shared_ptr<T>& item) { items.push_back(item); }
    const list<shared_ptr<T>>& getAll() const { return items; }
    shared_ptr<T> findByName(const string& name) {
        for (auto& it : items)
            if (it->getName() == name) return it;
        return nullptr;
    }
    bool update(const string& name, const shared_ptr<T>& newItem) {
        for (auto& it : items) {
            if (it->getName() == name) { it = newItem; return true; }
        }
        return false;
    }
    bool remove(const string& name) {
        for (auto it = items.begin(); it != items.end(); ++it) {
            if ((*it)->getName() == name) { items.erase(it); return true; }
        }
        return false;
    }
    bool takeOne(const string& name) {
        auto p = findByName(name);
        if (p && p->takeOne()) return true;
        return false;
    }
    bool addUnits(const string& name, int n) {
        auto p = findByName(name);
        if (p && n > 0) { p->addUnits(n); return true; }
        return false;
    }
    bool empty() const { return items.empty(); }
    size_t size() const { return items.size(); }
    template <typename Printer>
    void forEach(Printer printer) const {
        for (const auto& it : items) printer(it);
    }
};
template <typename T>
void showList(const Warehouse<T>& wh, const string& title) {
    cout << title << "\n";
    if (wh.empty()) {
        cout << " пусто" " \n";
        return;
    }
    cout << "  " << left
        << setw(22) << "Название"
        << setw(16) << "Категория"
        << setw(12) << "Кол-во" << "\n";
    wh.forEach([](const shared_ptr<T>& item) { item->print(); });
}
class Sklad {
private:
    Warehouse<Item> warehouse;
    int readInt(const string& prompt) {
        int value;
        while (true) {
            cout << prompt;
            if (cin >> value) {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return value;
            }
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "ошибка" "\n";
        }
    }
    string readLine(const string& prompt) {
        cout << prompt;
        string s;
        getline(cin, s);
        return s;
    }
    shared_ptr<Item> makeItem(const string& type, string name, int q) {
        if (type == "1") return make_shared<Pelmeni>(move(name), q);
        if (type == "2") return make_shared<Kotlety>(move(name), q);
        if (type == "3") return make_shared<Vareniki>(move(name), q);
        return make_shared<IceCream>(move(name), q);
    }
    void addItem() {
        cout << "1.Пельмени" "\n";
        cout << "2.Котлеты" "\n";
        cout << "3.Вареники" "\n";
        cout << "4.Мороженое " "\n";
        string type = readLine("Тип: ");
        string name = readLine("Название: ");
        if (warehouse.findByName(name)) {
            cout << "Товар уже существует" "\n";
            return;
        }
        int q = readInt("Количество: ");
        warehouse.add(makeItem(type, move(name), q));
        cout << "Товар добавлен" "\n";
    }
    void updateItem() {
        string name = readLine("Название товара для изменения: ");
        auto item = warehouse.findByName(name);
        if (!item) { cout << "Товар не найден" "\n"; return; }
        item->setCategory(readLine("Новая категория: "));
        item->setQuantity(readInt("Новое количество: "));
        cout << "Товар обновлён" "\n";
    }
    void removeItem() {
        string name = readLine("Название товара для удаления: ");
        if (warehouse.remove(name)) cout << "Товар удалён" "\n";
        else cout << "Товар не найден" "\n";
    }
    void findItem() {
        string name = readLine("Название товара: ");
        auto item = warehouse.findByName(name);
        if (!item) { cout << "Товар не найден" "\n"; return; }
        item->print();
    }
    void takeOne() {
        string name = readLine("Название товара: ");
        auto item = warehouse.findByName(name);
        if (!item) { cout << "Товар не найден" "\n"; return; }
        if (item->takeOne()) cout << "Взята 1. Остаток: " << item->getQuantity() << "\n";
        else cout << "Товар нет" "\n";
    }
    void addUnits() {
        string name = readLine("Название товара: ");
        auto item = warehouse.findByName(name);
        if (!item) { cout << "Товар не найден" "\n"; return; }
        int n = readInt("Сколько добавить: ");
        item->addUnits(n);
        cout << "Новое количество: " << item->getQuantity() << "\n";
    }
public:
    void run() {
        while (true) {  
            cout << "склад полуфабрикатов" "\n"
                << "1. Показать все товары" "\n"
                << "2. Добавить товар" "\n"
                << "3. Изменить товар" "\n"
                << "4. Удалить товар" "\n"
                << "5. Найти товар" "\n"
                << "6. Забрать 1 единицу" "\n"
                << "7. Увеличить количество" "\n"
                << "0. Выход" "\n";
            int c = readInt("Выбор: ");
            if (c == 0) { cout << "GGWP" "\n"; return; }
            try {
                if (c == 1) showList(warehouse, "Товары на складе:");
                else if (c == 2) addItem();
                else if (c == 3) updateItem();
                else if (c == 4) removeItem();
                else if (c == 5) findItem();
                else if (c == 6) takeOne();
                else if (c == 7) addUnits();
                else cout << "Неверный выбор" "\n";
            }
            catch (const exception& e) {
                cout << "Ошибка: " << e.what() << "\n";
            }
            catch (...) {
                cout << "Неизвестная ошибка" "\n";
            }
        }
    }
};
int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
    try {
        Sklad sklad;
        sklad.run();
    }
    catch (const exception& e) {
        cout << "Критическая ошибка: " << e.what() << "\n";
    }
    catch (...) {
        cout << "Неизвестная критическая ошибка" "\n";
    }
    return 0;
}