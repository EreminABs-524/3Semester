#include "Difficulty.hpp"
#include "Game.hpp"

#include <iostream>

using namespace std;

int main(int argc, char** argv) {
    bool demo = (argc > 1 && string(argv[1]) == "--demo");

    unique_ptr<IDifficultyStrategy> strategy;

    if (demo) {
        strategy = DifficultyFactory::create(1); // Лёгкий
        MinesweeperGame game(move(strategy));
        game.runDemo();
        return 0;
    }

    cout << "=== Лабораторная работа №5: Сапёр (вариант 5) ===\n";
    cout << "Выберите сложность:\n"
         << "  1. Лёгкий (9x9, 10 мин)\n"
         << "  2. Средний (16x16, 40 мин)\n"
         << "  3. Сложный (16x30, 99 мин)\n"
         << "  4. Пользовательский\n"
         << "Выбор: ";

    int choice = 1;
    cin >> choice;

    if (choice == 4) {
        int r, c, m;
        cout << "Введите строки, столбцы, количество мин: ";
        cin >> r >> c >> m;
        strategy = DifficultyFactory::createCustom(r, c, m);
    } else {
        strategy = DifficultyFactory::create(choice);
    }

    MinesweeperGame game(move(strategy));
    game.runConsole();

    return 0;
}