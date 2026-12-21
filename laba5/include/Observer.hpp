#pragma once

class Cells;

enum class GameState {
    Ready,
    Playing,
    Won,
    Lost
};

class IGameObserver {
public:
    virtual ~IGameObserver() = default;
    virtual void onBoardInitialized(int rows, int cols, int mines) = 0;
    virtual void onCellUpdated(int r, int c, const Cells& cell) = 0;
    virtual void onStateChanged(GameState state, int foundMines, int totalMines) = 0;
};