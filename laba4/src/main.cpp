#include "part1.hpp"
#include "part2.hpp"
#include "part3.hpp"

#include <cstdlib>
#include <iostream>
#include <string>

#ifndef RUN_PART_ONLY

static void printUsage(const char* prog) {
    std::cout << "Использование:\n"
              << "  " << prog << " 1      — часть 1 (примитивы синхронизации)\n"
              << "  " << prog << " 2      — часть 2 (вариант 8: проверка дат)\n"
              << "  " << prog << " 3      — часть 3 (алгоритм банкира)\n"
              << "  " << prog << " all    — выполнить все части\n"
              << "  " << prog << "        — интерактивное меню\n";
}

static void runAll() {
    runPart1();
    runPart2();
    runPart3();
}

static void interactiveMenu() {
    while (true) {
        std::cout << "\n=== Лабораторная работа №4, вариант 8 ===\n"
                  << "1. Часть 1: гонка и примитивы синхронизации\n"
                  << "2. Часть 2: проверка дат (вариант 8)\n"
                  << "3. Часть 3: алгоритм банкира (вариант 1)\n"
                  << "4. Выполнить всё\n"
                  << "0. Выход\n"
                  << "Выбор: ";

        int choice = 0;
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Некорректный ввод.\n";
            continue;
        }

        switch (choice) {
            case 1:
                runPart1();
                break;
            case 2:
                runPart2();
                break;
            case 3:
                runPart3();
                break;
            case 4:
                runAll();
                break;
            case 0:
                return;
            default:
                std::cout << "Неизвестный пункт меню.\n";
                break;
        }
    }
}

#endif // RUN_PART_ONLY

int main(int argc, char* argv[]) {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

#if defined(RUN_PART_ONLY) && RUN_PART_ONLY == 1
    runPart1();
    return 0;
#elif defined(RUN_PART_ONLY) && RUN_PART_ONLY == 2
    runPart2();
    return 0;
#elif defined(RUN_PART_ONLY) && RUN_PART_ONLY == 3
    runPart3();
    return 0;
#else
    if (argc == 1) {
        interactiveMenu();
        return 0;
    }

    if (argc != 2) {
        printUsage(argv[0]);
        return 1;
    }

    std::string arg = argv[1];

    if (arg == "1") {
        runPart1();
    } else if (arg == "2") {
        runPart2();
    } else if (arg == "3") {
        runPart3();
    } else if (arg == "all" || arg == "0") {
        runAll();
    } else if (arg == "-h" || arg == "--help") {
        printUsage(argv[0]);
    } else {
        std::cerr << "Неизвестный аргумент: " << arg << "\n";
        printUsage(argv[0]);
        return 1;
    }

    return 0;
#endif
}