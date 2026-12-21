#pragma once

#include <string>

enum class CellType {
    Hidden,
    Flagged,
    Empty,
    Number,
    Mine
};

class Cells {
protected:
    int adjacentMines_ = 0;

public:
    virtual ~Cells() = default;

    virtual CellType type() const = 0;
    virtual bool isRevealed() const = 0;
    virtual bool isFlagged() const = 0;
    virtual bool isMine() const = 0;
    virtual char symbol() const = 0;
    virtual int textureId() const = 0;
    virtual std::string name() const = 0;

    int adjacentMines() const { return adjacentMines_; }
};

class HiddenCells : public Cells {
public:
    CellType type() const override { return CellType::Hidden; }
    bool isRevealed() const override { return false; }
    bool isFlagged() const override { return false; }
    bool isMine() const override { return false; }
    char symbol() const override { return '#'; }
    int textureId() const override { return 0; }
    std::string name() const override { return "HiddenCells"; }
};

class FlaggedCells : public HiddenCells {
public:
    CellType type() const override { return CellType::Flagged; }
    bool isFlagged() const override { return true; }
    char symbol() const override { return 'F'; }
    int textureId() const override { return 1; }
    std::string name() const override { return "FlaggedCells"; }
};

class RevealedCells : public Cells {
public:
    bool isRevealed() const override { return true; }
    bool isFlagged() const override { return false; }
};

class EmptyCells : public RevealedCells {
public:
    CellType type() const override { return CellType::Empty; }
    bool isMine() const override { return false; }
    char symbol() const override { return ' '; }
    int textureId() const override { return 2; }
    std::string name() const override { return "EmptyCells"; }
};

class NumberCells : public RevealedCells {
public:
    explicit NumberCells(int n) {
        adjacentMines_ = n;
    }

    CellType type() const override { return CellType::Number; }
    bool isMine() const override { return false; }
    char symbol() const override { return static_cast<char>('0' + adjacentMines_); }
    int textureId() const override { return 2 + adjacentMines_; } // 3..10
    std::string name() const override { return "NumberCells"; }
};

class MineCells : public RevealedCells {
public:
    CellType type() const override { return CellType::Mine; }
    bool isMine() const override { return true; }
    char symbol() const override { return '*'; }
    int textureId() const override { return 11; }
    std::string name() const override { return "MineCells"; }
};