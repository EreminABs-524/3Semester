#pragma once

#include "Cells.hpp"
#include "Observer.hpp"

#include <memory>
#include <random>
#include <utility>
#include <vector>

class Board {
    int rows_;
    int cols_;
    int totalMines_;
    int flagsPlaced_ = 0;
    bool minesPlaced_ = false;
    bool gameOver_ = false;
    GameState state_ = GameState::Ready;

    std::vector<std::vector<std::unique_ptr<Cells>>> grid_;
    std::vector<std::vector<bool>> minesMap_;

    std::mt19937 rng_;
    IGameObserver* observer_ = nullptr;

    bool inBounds(int r, int c) const;
    int countAdjacentMines(int r, int c) const;
    std::vector<std::pair<int, int>> neighbors(int r, int c) const;
    void placeMinesAvoiding(int safeR, int safeC);
    void revealAllMines();
    void checkWin();

public:
    Board(int rows, int cols, int mines, IGameObserver* observer = nullptr);

    void setObserver(IGameObserver* obs) { observer_ = obs; }

    int rows() const { return rows_; }
    int cols() const { return cols_; }
    int totalMines() const { return totalMines_; }
    int flagsPlaced() const { return flagsPlaced_; }
    GameState state() const { return state_; }
    bool isGameOver() const { return gameOver_; }

    const Cells& cellAt(int r, int c) const { return *grid_[r][c]; }

    // true — если открыта безопасная клетка; false — мина или ошибка
    bool openCell(int r, int c);
    bool toggleFlag(int r, int c);
    int countCorrectFlags() const;
};