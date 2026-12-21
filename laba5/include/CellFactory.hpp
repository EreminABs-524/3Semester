#pragma once

#include "Cells.hpp"

#include <memory>

class CellFactory {
public:
    static std::unique_ptr<Cells> createHidden();
    static std::unique_ptr<Cells> createFlagged();
    static std::unique_ptr<Cells> createEmpty();
    static std::unique_ptr<Cells> createNumber(int n);
    static std::unique_ptr<Cells> createMine();

    static std::unique_ptr<Cells> createRevealed(bool isMine, int adjacent);
};