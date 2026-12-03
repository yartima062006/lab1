#include "SciFi.h"
#include "Exceptions.h"
#include "Utils.h"

SciFi::SciFi() : Base(), hasFilms(false) { std::cout << "[SciFi] вызван конструктор без параметров\n"; }
SciFi::SciFi(const std::string& f, const std::string* w, int n, bool films)
    : Base(f, w, n), hasFilms(films) { std::cout << "[SciFi] вызван конструктор с параметрами\n"; }
SciFi::SciFi(const SciFi& o) : Base(o), hasFilms(o.hasFilms) { std::cout << "[SciFi] вызван конструктор копирования\n"; }
SciFi::~SciFi() { std::cout << "[SciFi] вызван деструктор (" << fio << ")\n"; }
SciFi& SciFi::operator=(const SciFi& o) { Base::operator=(o); hasFilms = o.hasFilms; return *this; }

bool SciFi::getHasFilms() const { return hasFilms; }
void SciFi::setHasFilms(bool v) { hasFilms = v; }

std::string SciFi::getType() const { return "SciFi"; }
Base* SciFi::clone() const { return new SciFi(*this); }

void SciFi::print(std::ostream& os) const {
    os << "[Фантаст]\n";
    Base::print(os);
    os << "  Экранизации: " << (hasFilms ? "да" : "нет") << "\n";
}

void SciFi::input() { inputBase(); hasFilms = readBool("Сняты ли фильмы по книгам"); }

void SciFi::save(std::ostream& os) const { Base::save(os); os << (hasFilms ? 1 : 0) << "\n"; }
void SciFi::load(std::istream& is) {
    Base::load(is);
    std::string line;
    if (!std::getline(is, line) || (line != "0" && line != "1"))
        throw FileException("некорректный признак экранизаций у фантаста");
    hasFilms = (line == "1");
}

void SciFi::printExtraMenu() const { std::cout << "4. Изменить признак экранизаций\n"; }
bool SciFi::editExtra(int c) {
    if (c == 4) { setHasFilms(readBool("Сняты ли фильмы")); return true; }
    return false;
}
