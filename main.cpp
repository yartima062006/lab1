#include <iostream>
#include "Keeper.h"
#include "Poet.h"
#include "Novelist.h"
#include "SciFi.h"
#include "Exceptions.h"
#include "Utils.h"
#ifdef _WIN32
#include <windows.h>
#endif

static void addObject(Keeper& k) {
    std::cout << "1. Поэт\n2. Романист\n3. Фантаст\n0. Отмена\n";
    int t = readInt("Тип: ", 0, 3);
    if (t == 0) return;
    Base* obj = (t == 1) ? static_cast<Base*>(new Poet())
              : (t == 2) ? static_cast<Base*>(new Novelist())
                         : static_cast<Base*>(new SciFi());
    try { obj->input(); k.add(obj); }
    catch (...) { delete obj; throw; }
    std::cout << "Добавлено.\n";
}

int main() {
#ifdef _WIN32
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
#endif
    Keeper keeper;
    bool run = true;
    while (run) {
        std::cout << "\n===== Печатные издания =====\n"
                     "1. Добавить автора\n2. Удалить автора\n3. Показать всех\n"
                     "4. Показать одного\n5. Редактировать\n"
                     "6. Сохранить в файл\n7. Загрузить из файла\n0. Выход\n";
        try {
            int c = readInt("Выбор: ", 0, 7);
            switch (c) {
            case 1: addObject(keeper); break;
            case 2:
                keeper.remove(readInt("Номер: ", 1, 1000000) - 1);
                std::cout << "Удалено.\n"; break;
            case 3: std::cout << keeper; break;
            case 4: std::cout << keeper[readInt("Номер: ", 1, 1000000) - 1]; break;
            case 5: keeper[readInt("Номер: ", 1, 1000000) - 1].edit(); break;
            case 6: keeper.saveToFile(readLine("Имя файла: ")); std::cout << "Сохранено.\n"; break;
            case 7: keeper.loadFromFile(readLine("Имя файла: ")); std::cout << "Загружено.\n"; break;
            case 0: run = false; break;
            }
        } catch (const LabException& e) {
            std::cout << "! " << e.what() << "\n";
            if (std::cin.eof()) run = false;
        }
    }
    return 0;
}
