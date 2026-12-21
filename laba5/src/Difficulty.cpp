#include "Difficulty.hpp"

std::unique_ptr<IDifficultyStrategy> DifficultyFactory::create(int choice) {
    switch (choice) {
        case 1: return std::make_unique<EasyStrategy>();
        case 2: return std::make_unique<MediumStrategy>();
        case 3: return std::make_unique<HardStrategy>();
        default: return std::make_unique<EasyStrategy>();
    }
}

std::unique_ptr<IDifficultyStrategy> DifficultyFactory::createCustom(
    int rows, int cols, int mines) {
    return std::make_unique<CustomStrategy>(rows, cols, mines);
}