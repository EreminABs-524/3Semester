#include "Board.hpp"

#include "CellFactory.hpp"

#include <algorithm>
#include <queue>

using namespace std;

Board::Board(int rows, int cols, int mines, IGameObserver* observer)
    : rows_(rows), cols_(cols), totalMines_(mines),
      rng_(std::random_device{}()), observer_(observer) {

    grid_.resize(rows_);
    minesMap_.assign(rows_, vector<bool>(cols_, false));

    for (int r = 0; r < rows_; ++r) {
        grid_[r].reserve(cols_);
        for (int c = 0; c < cols_; ++c) {
            grid_[r].push_back(CellFactory::createHidden());
        }
    }

    if (observer_) {
        observer_->onBoardInitialized(rows_, cols_, totalMines_);
    }
}

bool Board::inBounds(int r, int c) const {
    return r >= 0 && r < rows_ && c >= 0 && c < cols_;
}

vector<pair<int, int>> Board::neighbors(int r, int c) const {
    vector<pair<int, int>> res;
    for (int dr = -1; dr <= 1; ++dr) {
        for (int dc = -1; dc <= 1; ++dc) {
            if (dr == 0 && dc == 0) continue;
            int nr = r + dr;
            int nc = c + dc;
            if (inBounds(nr, nc)) res.emplace_back(nr, nc);
        }
    }
    return res;
}

int Board::countAdjacentMines(int r, int c) const {
    int cnt = 0;
    for (auto [nr, nc] : neighbors(r, c)) {
        if (minesMap_[nr][nc]) ++cnt;
    }
    return cnt;
}

void Board::placeMinesAvoiding(int safeR, int safeC) {
    vector<pair<int, int>> candidates;

    auto isSafeZone = [&](int r, int c) {
        return abs(r - safeR) <= 1 && abs(c - safeC) <= 1;
    };

    for (int r = 0; r < rows_; ++r) {
        for (int c = 0; c < cols_; ++c) {
            if (!isSafeZone(r, c)) {
                candidates.emplace_back(r, c);
            }
        }
    }

    // Если поле слишком маленькое и безопасная зона заняла все клетки,
    // разрешаем ставить мины везде, кроме самой нажатой клетки.
    if (static_cast<int>(candidates.size()) < totalMines_) {
        candidates.clear();
        for (int r = 0; r < rows_; ++r) {
            for (int c = 0; c < cols_; ++c) {
                if (r != safeR || c != safeC) {
                    candidates.emplace_back(r, c);
                }
            }
        }
    }

    shuffle(candidates.begin(), candidates.end(), rng_);

    int minesToPlace = min(totalMines_, static_cast<int>(candidates.size()));
    for (int i = 0; i < minesToPlace; ++i) {
        auto [r, c] = candidates[i];
        minesMap_[r][c] = true;
    }

    minesPlaced_ = true;
    state_ = GameState::Playing;
}

bool Board::openCell(int r, int c) {
    if (gameOver_ || !inBounds(r, c)) return false;
    if (grid_[r][c]->isFlagged() || grid_[r][c]->isRevealed()) return false;

    if (!minesPlaced_) {
        placeMinesAvoiding(r, c);
    }

    if (minesMap_[r][c]) {
        grid_[r][c] = CellFactory::createMine();
        if (observer_) observer_->onCellUpdated(r, c, *grid_[r][c]);

        gameOver_ = true;
        state_ = GameState::Lost;
        revealAllMines();

        if (observer_) {
            observer_->onStateChanged(state_, countCorrectFlags(), totalMines_);
        }
        return false;
    }

    queue<pair<int, int>> q;
    q.emplace(r, c);

    while (!q.empty()) {
        auto [cr, cc] = q.front();
        q.pop();

        if (!inBounds(cr, cc)) continue;
        if (grid_[cr][cc]->isRevealed() || grid_[cr][cc]->isFlagged()) continue;

        int adj = countAdjacentMines(cr, cc);
        grid_[cr][cc] = CellFactory::createRevealed(false, adj);
        if (observer_) observer_->onCellUpdated(cr, cc, *grid_[cr][cc]);

        if (adj == 0) {
            for (auto [nr, nc] : neighbors(cr, cc)) {
                if (!grid_[nr][nc]->isRevealed() &&
                    !grid_[nr][nc]->isFlagged()) {
                    q.emplace(nr, nc);
                }
            }
        }
    }

    checkWin();
    return true;
}

bool Board::toggleFlag(int r, int c) {
    if (gameOver_ || !inBounds(r, c)) return false;
    if (grid_[r][c]->isRevealed()) return false;

    if (grid_[r][c]->type() == CellType::Hidden) {
        grid_[r][c] = CellFactory::createFlagged();
        ++flagsPlaced_;
    } else if (grid_[r][c]->type() == CellType::Flagged) {
        grid_[r][c] = CellFactory::createHidden();
        --flagsPlaced_;
    } else {
        return false;
    }

    if (observer_) observer_->onCellUpdated(r, c, *grid_[r][c]);
    return true;
}

void Board::revealAllMines() {
    for (int r = 0; r < rows_; ++r) {
        for (int c = 0; c < cols_; ++c) {
            if (minesMap_[r][c] && grid_[r][c]->type() != CellType::Mine) {
                grid_[r][c] = CellFactory::createMine();
                if (observer_) observer_->onCellUpdated(r, c, *grid_[r][c]);
            }
        }
    }
}

void Board::checkWin() {
    int revealedSafe = 0;
    int safeCells = rows_ * cols_ - totalMines_;

    for (int r = 0; r < rows_; ++r) {
        for (int c = 0; c < cols_; ++c) {
            if (grid_[r][c]->isRevealed() && !minesMap_[r][c]) {
                ++revealedSafe;
            }
        }
    }

    if (revealedSafe == safeCells) {
        gameOver_ = true;
        state_ = GameState::Won;

        // Автоматически помечаем оставшиеся мины флагами
        for (int r = 0; r < rows_; ++r) {
            for (int c = 0; c < cols_; ++c) {
                if (minesMap_[r][c] && grid_[r][c]->type() == CellType::Hidden) {
                    grid_[r][c] = CellFactory::createFlagged();
                    ++flagsPlaced_;
                    if (observer_) observer_->onCellUpdated(r, c, *grid_[r][c]);
                }
            }
        }

        if (observer_) {
            observer_->onStateChanged(state_, countCorrectFlags(), totalMines_);
        }
    }
}

int Board::countCorrectFlags() const {
    int cnt = 0;
    for (int r = 0; r < rows_; ++r) {
        for (int c = 0; c < cols_; ++c) {
            if (minesMap_[r][c] && grid_[r][c]->isFlagged()) {
                ++cnt;
            }
        }
    }
    return cnt;
}