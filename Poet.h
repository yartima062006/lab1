#pragma once
#include "Base.h"

// Поэт: ФИО, годы жизни, основные произведения
class Poet : public Base {
    std::string lifeYears;
public:
    Poet();
    Poet(const std::string& fio, const std::string* works, int n, const std::string& years);
    Poet(const Poet& other);
    ~Poet() override;
    Poet& operator=(const Poet& other);

    const std::string& getLifeYears() const;
    void setLifeYears(const std::string& v);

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
