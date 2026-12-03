#include "Poet.h"
#include "Exceptions.h"
#include "Utils.h"

Poet::Poet() : Base(), lifeYears("") { std::cout << "[Poet] вызван конструктор без параметров\n"; }
Poet::Poet(const std::string& f, const std::string* w, int n, const std::string& y)
    : Base(f, w, n), lifeYears(y) { std::cout << "[Poet] вызван конструктор с параметрами\n"; }
Poet::Poet(const Poet& o) : Base(o), lifeYears(o.lifeYears) { std::cout << "[Poet] вызван конструктор копирования\n"; }
Poet::~Poet() { std::cout << "[Poet] вызван деструктор (" << fio << ")\n"; }
Poet& Poet::operator=(const Poet& o) { Base::operator=(o); lifeYears = o.lifeYears; return *this; }

const std::string& Poet::getLifeYears() const { return lifeYears; }
void Poet::setLifeYears(const std::string& v) { lifeYears = v; }

std::string Poet::getType() const { return "Poet"; }
Base* Poet::clone() const { return new Poet(*this); }

void Poet::print(std::ostream& os) const {
    os << "[Поэт]\n";
    Base::print(os);
    os << "  Годы жизни: " << lifeYears << "\n";
}

void Poet::input() { inputBase(); lifeYears = readLine("Годы жизни: "); }

void Poet::save(std::ostream& os) const { Base::save(os); os << lifeYears << "\n"; }
void Poet::load(std::istream& is) {
    Base::load(is);
    if (!std::getline(is, lifeYears)) throw FileException("не удалось прочитать годы жизни поэта");
}

void Poet::printExtraMenu() const { std::cout << "4. Изменить годы жизни\n"; }
bool Poet::editExtra(int c) {
    if (c == 4) { setLifeYears(readLine("Годы жизни: ")); return true; }
    return false;
}
