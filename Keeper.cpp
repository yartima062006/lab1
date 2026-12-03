#include "Keeper.h"
#include "Exceptions.h"
#include "Poet.h"
#include "Novelist.h"
#include "SciFi.h"
#include <fstream>
#include <utility>

Keeper::Keeper() : items(nullptr), count(0), capacity(0) {
    std::cout << "[Keeper] вызван конструктор без параметров\n";
}

Keeper::Keeper(const Keeper& o) : items(nullptr), count(0), capacity(0) {
    copyFrom(o);
    std::cout << "[Keeper] вызван конструктор копирования\n";
}

Keeper::~Keeper() {
    clear();
    delete[] items;
    std::cout << "[Keeper] вызван деструктор\n";
}

Keeper& Keeper::operator=(const Keeper& o) {
    if (this != &o) { clear(); copyFrom(o); }
    return *this;
}

void Keeper::copyFrom(const Keeper& o) {
    delete[] items;
    capacity = o.count > 4 ? o.count : 4;
    items = new Base*[capacity];
    count = 0;
    for (int i = 0; i < o.count; ++i) items[count++] = o.items[i]->clone();
}

void Keeper::grow() {
    int newCap = capacity == 0 ? 4 : capacity * 2;
    Base** tmp = new Base*[newCap];
    for (int i = 0; i < count; ++i) tmp[i] = items[i];
    delete[] items;
    items = tmp;
    capacity = newCap;
}

int Keeper::size() const { return count; }

void Keeper::add(Base* obj) {
    if (!obj) throw LabException("Попытка добавить пустой указатель");
    if (count == capacity) grow();
    items[count++] = obj;
}

void Keeper::remove(int index) {
    if (index < 0 || index >= count)
        throw IndexException("объект №" + std::to_string(index + 1) + " отсутствует в контейнере");
    delete items[index];
    for (int i = index; i < count - 1; ++i) items[i] = items[i + 1];
    --count;
}

void Keeper::clear() {
    for (int i = 0; i < count; ++i) delete items[i];
    count = 0;
}

Base& Keeper::operator[](int i) {
    if (i < 0 || i >= count) throw IndexException("объект №" + std::to_string(i + 1) + " отсутствует в контейнере");
    return *items[i];
}
const Base& Keeper::operator[](int i) const {
    if (i < 0 || i >= count) throw IndexException("объект №" + std::to_string(i + 1) + " отсутствует в контейнере");
    return *items[i];
}

Base* Keeper::createByType(const std::string& t) {
    if (t == "Poet") return new Poet();
    if (t == "Novelist") return new Novelist();
    if (t == "SciFi") return new SciFi();
    throw FileException("неизвестный тип объекта в файле: \"" + t + "\"");
}

void Keeper::saveToFile(const std::string& path) const {
    std::ofstream f(path);
    if (!f) throw FileException("не удалось открыть \"" + path + "\" для записи");
    f << count << "\n";
    for (int i = 0; i < count; ++i) {
        f << items[i]->getType() << "\n";
        items[i]->save(f);
    }
    if (!f) throw FileException("ошибка записи в \"" + path + "\"");
}

void Keeper::loadFromFile(const std::string& path) {
    std::ifstream f(path);
    if (!f) throw FileException("не удалось открыть \"" + path + "\" для чтения");
    std::string line;
    if (!std::getline(f, line)) throw FileException("файл пуст");
    int n = 0;
    try { n = std::stoi(line); } catch (...) { throw FileException("некорректное количество объектов: " + line); }
    if (n < 0) throw FileException("отрицательное количество объектов");

    // читаем во временный контейнер: при ошибке текущие данные не теряются
    Keeper tmp;
    for (int i = 0; i < n; ++i) {
        if (!std::getline(f, line)) throw FileException("файл оборвался на объекте №" + std::to_string(i + 1));
        Base* obj = createByType(line);
        try { obj->load(f); tmp.add(obj); }
        catch (...) { delete obj; throw; }
    }
    std::swap(items, tmp.items);
    std::swap(count, tmp.count);
    std::swap(capacity, tmp.capacity);
}

std::ostream& operator<<(std::ostream& os, const Keeper& k) {
    if (k.size() == 0) { os << "Контейнер пуст\n"; return os; }
    for (int i = 0; i < k.size(); ++i) os << "#" << i + 1 << " " << k[i] << "\n";
    return os;
}
