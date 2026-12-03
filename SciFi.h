#pragma once
#include "Base.h"

// Фантаст: ФИО, произведения, сняты ли фильмы по книгам
class SciFi : public Base {
    bool hasFilms;
public:
    SciFi();
    SciFi(const std::string& fio, const std::string* works, int n, bool films);
    SciFi(const SciFi& other);
    ~SciFi() override;
    SciFi& operator=(const SciFi& other);

    bool getHasFilms() const;
    void setHasFilms(bool v);

    std::string getType() const override;
    Base* clone() const override;
    void print(std::ostream& os) const override;
    void input() override;
    void save(std::ostream& os) const override;
    void load(std::istream& is) override;
protected:
    void printExtraMenu() const override;
    bool editExtra(int choice) override;
};
