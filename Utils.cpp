#include "Utils.h"
#include "Exceptions.h"
#include <iostream>
#include <stdexcept>

std::string readLine(const std::string& prompt) {
    std::cout << prompt;
    std::string s;
    if (!std::getline(std::cin, s))
        throw InputException("поток ввода закрыт");
    return s;
}

int readInt(const std::string& prompt, int minVal, int maxVal) {
    std::string s = readLine(prompt);
    int v = 0;
    try {
        size_t pos = 0;
        v = std::stoi(s, &pos);
        if (pos != s.size()) throw std::invalid_argument("tail");
    } catch (const std::invalid_argument&) {
        throw InputException("ожидалось целое число, получено \"" + s + "\"");
    } catch (const std::out_of_range&) {
        throw InputException("число слишком велико");
    }
    if (v < minVal || v > maxVal)
        throw InputException("число должно быть в диапазоне [" + std::to_string(minVal) +
                             "; " + std::to_string(maxVal) + "]");
    return v;
}

bool readBool(const std::string& prompt) {
    return readInt(prompt + " (1 - да, 0 - нет): ", 0, 1) == 1;
}
