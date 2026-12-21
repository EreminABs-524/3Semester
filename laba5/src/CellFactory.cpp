#include "CellFactory.hpp"

std::unique_ptr<Cells> CellFactory::createHidden() {
    return std::make_unique<HiddenCells>();
}

std::unique_ptr<Cells> CellFactory::createFlagged() {
    return std::make_unique<FlaggedCells>();
}

std::unique_ptr<Cells> CellFactory::createEmpty() {
    return std::make_unique<EmptyCells>();
}

std::unique_ptr<Cells> CellFactory::createNumber(int n) {
    return std::make_unique<NumberCells>(n);
}

std::unique_ptr<Cells> CellFactory::createMine() {
    return std::make_unique<MineCells>();
}

std::unique_ptr<Cells> CellFactory::createRevealed(bool isMine, int adjacent) {
    if (isMine) return createMine();
    if (adjacent == 0) return createEmpty();
    return createNumber(adjacent);
}