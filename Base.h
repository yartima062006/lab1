#pragma once
#include <string>
#include <iostream>

// Абстрактный базовый класс «Печатное издание»: автор и его произведения
class Base {
protected:
    std::string fio;
    std::string* works;   // динамический массив произведений
    int worksCount;

    void copyWorksFrom(const std::string* src, int n);

public:
    Base();
    Base(const std::string& fio, const std::string* works, int n);
    Base(const Base& other);
    virtual ~Base();
    Base& operator=(const Base& other);

    // get / set
    const std::string& getFio() const;
    void setFio(const std::string& value);
    int getWorksCount() const;
    const std::string& getWork(int index) const;
    void setWork(int index, const std::string& value);
    void setWorks(const std::string* src, int n);
    void addWork(const std::string& work);
    void removeWork(int index);

    // чисто виртуальные методы
    virtual std::string getType() const = 0;
    virtual Base* clone() const = 0;
    virtual void print(std::ostream& os) const = 0;   // имеет реализацию для общих полей
    virtual void input() = 0;

    // сохранение / загрузка (строка = поле)
    virtual void save(std::ostream& os) const;
    virtual void load(std::istream& is);

    // редактирование через меню
    void edit();

protected:
    virtual void printExtraMenu() const {}
    virtual bool editExtra(int) { return false; }
    void inputBase();
};

std::ostream& operator<<(std::ostream& os, const Base& obj);
