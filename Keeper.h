#pragma once
#include "Base.h"
#include <string>

// Контейнер для хранения производных объектов Base (динамический массив указателей)
class Keeper {
    Base** items;
    int count;
    int capacity;

    void grow();
    void copyFrom(const Keeper& other);
    static Base* createByType(const std::string& type);
public:
    Keeper();
    Keeper(const Keeper& other);
    ~Keeper();
    Keeper& operator=(const Keeper& other);

    int size() const;
    void add(Base* obj);          // Keeper берёт объект во владение
    void remove(int index);
    void clear();
    Base& operator[](int index);
    const Base& operator[](int index) const;

    void saveToFile(const std::string& path) const;
    void loadFromFile(const std::string& path);
};

std::ostream& operator<<(std::ostream& os, const Keeper& k);
