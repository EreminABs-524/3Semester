#pragma once

#include "Board.hpp"
#include "Difficulty.hpp"
#include "Observer.hpp"

#include <memory>
#include <string>
#include <vector>

class ConsoleRenderer : public IGameObserver {
    int rows_ = 0;
    int cols_ = 0;
    int mines_ = 0;
    std::vector<std::string> buffer_;

    void rebuildBuffer(const Board& board);

public:
    void attach(Board& board);
    void render(const Board& board, bool showAll = false) const;

    void onBoardInitialized(int rows, int cols, int mines) override;
    void onCellUpdated(int r, int c, const Cells& cell) override;
    void onStateChanged(GameState state, int foundMines, int totalMines) override;
};

class GameLogger : public IGameObserver {
public:
    void onBoardInitialized(int rows, int cols, int mines) override;
    void onCellUpdated(int r, int c, const Cells& cell) override;
    void onStateChanged(GameState state, int foundMines, int totalMines) override;
};

class MinesweeperGame {
    std::unique_ptr<Board> board_;
    std::unique_ptr<IGameObserver> renderer_;
    std::unique_ptr<IGameObserver> logger_;
    DifficultyConfig config_;

public:
    explicit MinesweeperGame(std::unique_ptr<IDifficultyStrategy> strategy);

    void runConsole();
    void runDemo();

    Board& board() { return *board_; }
};