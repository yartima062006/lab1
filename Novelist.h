#pragma once
#include "Base.h"

// Романист: ФИО, годы жизни, произведения, краткая биография
class Novelist : public Base {
    std::string lifeYears;
    std::string biography;
public:
    Novelist();
    Novelist(const std::string& fio, const std::string* works, int n,
             const std::string& years, const std::string& bio);
    Novelist(const Novelist& other);
    ~Novelist() override;
    Novelist& operator=(const Novelist& other);

    const std::string& getLifeYears() const;
    void setLifeYears(const std::string& v);
    const std::string& getBiography() const;
    void setBiography(const std::string& v);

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
