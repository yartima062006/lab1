#include "Base.h"
#include "Exceptions.h"
#include "Utils.h"

void Base::copyWorksFrom(const std::string* src, int n) {
    delete[] works;
    works = nullptr;
    worksCount = n;
    if (n > 0) {
        works = new std::string[n];
        for (int i = 0; i < n; ++i) works[i] = src[i];
    }
}

Base::Base() : fio(""), works(nullptr), worksCount(0) {
    std::cout << "[Base] вызван конструктор без параметров\n";
}

Base::Base(const std::string& f, const std::string* w, int n)
    : fio(f), works(nullptr), worksCount(0) {
    copyWorksFrom(w, n);
    std::cout << "[Base] вызван конструктор с параметрами\n";
}

Base::Base(const Base& o) : fio(o.fio), works(nullptr), worksCount(0) {
    copyWorksFrom(o.works, o.worksCount);
    std::cout << "[Base] вызван конструктор копирования\n";
}

Base::~Base() {
    delete[] works;
    std::cout << "[Base] вызван деструктор (" << fio << ")\n";
}

Base& Base::operator=(const Base& o) {
    if (this != &o) {
        fio = o.fio;
        copyWorksFrom(o.works, o.worksCount);
    }
    return *this;
}

const std::string& Base::getFio() const { return fio; }
void Base::setFio(const std::string& v) { fio = v; }
int Base::getWorksCount() const { return worksCount; }

const std::string& Base::getWork(int i) const {
    if (i < 0 || i >= worksCount) throw IndexException("произведение №" + std::to_string(i + 1) + " не существует");
    return works[i];
}
void Base::setWork(int i, const std::string& v) {
    if (i < 0 || i >= worksCount) throw IndexException("произведение №" + std::to_string(i + 1) + " не существует");
    works[i] = v;
}
void Base::setWorks(const std::string* src, int n) { copyWorksFrom(src, n); }

void Base::addWork(const std::string& w) {
    std::string* tmp = new std::string[worksCount + 1];
    for (int i = 0; i < worksCount; ++i) tmp[i] = works[i];
    tmp[worksCount] = w;
    delete[] works;
    works = tmp;
    ++worksCount;
}

void Base::removeWork(int i) {
    if (i < 0 || i >= worksCount) throw IndexException("произведение №" + std::to_string(i + 1) + " не существует");
    std::string* tmp = (worksCount > 1) ? new std::string[worksCount - 1] : nullptr;
    for (int k = 0, j = 0; k < worksCount; ++k)
        if (k != i) tmp[j++] = works[k];
    delete[] works;
    works = tmp;
    --worksCount;
}

void Base::print(std::ostream& os) const {
    os << "  ФИО: " << fio << "\n  Произведения (" << worksCount << "):\n";
    for (int i = 0; i < worksCount; ++i) os << "    " << i + 1 << ". " << works[i] << "\n";
}

void Base::save(std::ostream& os) const {
    os << fio << "\n" << worksCount << "\n";
    for (int i = 0; i < worksCount; ++i) os << works[i] << "\n";
}

void Base::load(std::istream& is) {
    std::string line;
    if (!std::getline(is, fio)) throw FileException("не удалось прочитать ФИО");
    if (!std::getline(is, line)) throw FileException("не удалось прочитать число произведений");
    int n = 0;
    try { n = std::stoi(line); } catch (...) { throw FileException("некорректное число произведений: " + line); }
    if (n < 0) throw FileException("отрицательное число произведений");
    delete[] works;
    works = (n > 0) ? new std::string[n] : nullptr;
    worksCount = n;
    for (int i = 0; i < n; ++i)
        if (!std::getline(is, works[i])) throw FileException("файл оборвался на списке произведений");
}

void Base::inputBase() {
    fio = readLine("ФИО: ");
    int n = readInt("Количество произведений (0-100): ", 0, 100);
    delete[] works;
    works = (n > 0) ? new std::string[n] : nullptr;
    worksCount = n;
    for (int i = 0; i < n; ++i) works[i] = readLine("  Произведение " + std::to_string(i + 1) + ": ");
}

void Base::edit() {
    while (true) {
        std::cout << "\n--- Редактирование: " << fio << " ---\n"
                     "1. Изменить ФИО\n2. Добавить произведение\n3. Удалить произведение\n";
        printExtraMenu();
        std::cout << "0. Назад\n";
        try {
            int c = readInt("Выбор: ", 0, 20);
            if (c == 0) return;
            if (c == 1) setFio(readLine("Новое ФИО: "));
            else if (c == 2) addWork(readLine("Название: "));
            else if (c == 3) removeWork(readInt("Номер произведения: ", 1, worksCount) - 1);
            else if (!editExtra(c)) std::cout << "Нет такого пункта\n";
        } catch (const LabException& e) {
            std::cout << e.what() << "\n";
        }
    }
}

std::ostream& operator<<(std::ostream& os, const Base& obj) {
    obj.print(os);
    return os;
}
