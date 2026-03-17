#include "Header.h"
#include <iostream>
#include <limits>

int main() {
    std::setlocale(LC_ALL, "RU");
    int V;
    do {
        std::cout << "Выберите задачу:\n";
        std::cout << "1 - ListWork69 (циклический список, вывод с шагом)\n";
        std::cout << "2 - ListWork41 (двусвязный список, элементы между min и max)\n";
        std::cout << "3 - ListWork44 (TList, добавление в конец)\n";
        std::cout << "4 - ListWork47 (список с барьером, добавление)\n";
        std::cout << "5 - Задача 8 (слова по длине)\n";
        std::cout << "0 - Выход\n";
        std::cout << "Ваш выбор: ";
        std::cin >> V;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        switch (V) {
        case 1: N_1(); break;
        case 2: N_2(); break;
        case 3: N_3(); break;
        case 4: N_4(); break;
        case 5: N_5(); break;
        case 0: std::cout << "Программа завершена.\n"; break;
        default: std::cout << "Неверный выбор.\n";
        }
        std::cout << std::endl;
    } while (V != 0);
    return 0;
}