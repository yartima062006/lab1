#include "Novelist.h"
#include "Exceptions.h"
#include "Utils.h"

Novelist::Novelist() : Base(), lifeYears(""), biography("") { std::cout << "[Novelist] вызван конструктор без параметров\n"; }
Novelist::Novelist(const std::string& f, const std::string* w, int n, const std::string& y, const std::string& b)
    : Base(f, w, n), lifeYears(y), biography(b) { std::cout << "[Novelist] вызван конструктор с параметрами\n"; }
Novelist::Novelist(const Novelist& o) : Base(o), lifeYears(o.lifeYears), biography(o.biography) {
    std::cout << "[Novelist] вызван конструктор копирования\n";
}
Novelist::~Novelist() { std::cout << "[Novelist] вызван деструктор (" << fio << ")\n"; }
Novelist& Novelist::operator=(const Novelist& o) {
    Base::operator=(o); lifeYears = o.lifeYears; biography = o.biography; return *this;
}

const std::string& Novelist::getLifeYears() const { return lifeYears; }
void Novelist::setLifeYears(const std::string& v) { lifeYears = v; }
const std::string& Novelist::getBiography() const { return biography; }
void Novelist::setBiography(const std::string& v) { biography = v; }

std::string Novelist::getType() const { return "Novelist"; }
Base* Novelist::clone() const { return new Novelist(*this); }

void Novelist::print(std::ostream& os) const {
    os << "[Романист]\n";
    Base::print(os);
    os << "  Годы жизни: " << lifeYears << "\n  Биография: " << biography << "\n";
}

void Novelist::input() {
    inputBase();
    lifeYears = readLine("Годы жизни: ");
    biography = readLine("Краткая биография: ");
}

void Novelist::save(std::ostream& os) const { Base::save(os); os << lifeYears << "\n" << biography << "\n"; }
void Novelist::load(std::istream& is) {
    Base::load(is);
    if (!std::getline(is, lifeYears) || !std::getline(is, biography))
        throw FileException("не удалось прочитать данные романиста");
}

void Novelist::printExtraMenu() const { std::cout << "4. Изменить годы жизни\n5. Изменить биографию\n"; }
bool Novelist::editExtra(int c) {
    if (c == 4) { setLifeYears(readLine("Годы жизни: ")); return true; }
    if (c == 5) { setBiography(readLine("Биография: ")); return true; }
    return false;
}
