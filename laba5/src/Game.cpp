#include "Game.hpp"

#include <iomanip>
#include <iostream>

using namespace std;

void ConsoleRenderer::attach(Board& board) {
    board.setObserver(this);
}

void ConsoleRenderer::rebuildBuffer(const Board& board) {
    rows_ = board.rows();
    cols_ = board.cols();
    buffer_.assign(rows_, string(cols_, '#'));

    for (int r = 0; r < rows_; ++r) {
        for (int c = 0; c < cols_; ++c) {
            buffer_[r][c] = board.cellAt(r, c).symbol();
        }
    }
}

void ConsoleRenderer::render(const Board& board, bool /*showAll*/) const {
    cout << "   ";
    for (int c = 0; c < board.cols(); ++c) {
        cout << setw(2) << c << " ";
    }
    cout << "\n";

    for (int r = 0; r < board.rows(); ++r) {
        cout << setw(2) << r << " ";
        for (int c = 0; c < board.cols(); ++c) {
            cout << " " << board.cellAt(r, c).symbol() << " ";
        }
        cout << "\n";
    }
    cout << "Флаги: " << board.flagsPlaced()
         << " / Мин всего: " << board.totalMines() << "\n";
}

void ConsoleRenderer::onBoardInitialized(int rows, int cols, int mines) {
    rows_ = rows;
    cols_ = cols;
    mines_ = mines;
    cout << "[Observer] Поле " << rows_ << "x" << cols_
         << " создано, мин: " << mines_ << "\n";
}

void ConsoleRenderer::onCellUpdated(int r, int c, const Cells& cell) {
    cout << "[Observer] Клетка (" << r << "," << c
         << ") -> " << cell.name() << "\n";
}

void ConsoleRenderer::onStateChanged(GameState state, int foundMines, int totalMines) {
    if (state == GameState::Won) {
        cout << "\n=== ПОБЕДА! ===\n";
    } else if (state == GameState::Lost) {
        cout << "\n=== ПОРАЖЕНИЕ! ===\n";
    }

    cout << "Найдено мин (флаги на минах): " << foundMines
         << " из " << totalMines << "\n";
}


void GameLogger::onBoardInitialized(int rows, int cols, int mines) {
    cout << "[Log] Init board " << rows << "x" << cols
         << ", mines=" << mines << "\n";
}

void GameLogger::onCellUpdated(int, int, const Cells&) {
    // Логирование каждого хода можно включить при необходимости
}

void GameLogger::onStateChanged(GameState state, int foundMines, int totalMines) {
    cout << "[Log] GameState=" << static_cast<int>(state)
         << ", found=" << foundMines << "/" << totalMines << "\n";
}

MinesweeperGame::MinesweeperGame(std::unique_ptr<IDifficultyStrategy> strategy) {
    config_ = strategy->getConfig();

    if (config_.mines >= config_.rows * config_.cols) {
        config_.mines = max(1, config_.rows * config_.cols - 1);
    }

    renderer_ = make_unique<ConsoleRenderer>();
    logger_ = make_unique<GameLogger>();

    board_ = make_unique<Board>(config_.rows, config_.cols, config_.mines);
    board_->setObserver(renderer_.get());
}

void MinesweeperGame::runConsole() {
    cout << "=== Сапёр (вариант 5) ===\n";
    cout << "Уровень: " << config_.name << "\n";
    cout << "Команды:\n"
         << "  o x y — открыть клетку (x — строка, y — столбец)\n"
         << "  f x y — поставить/снять флаг\n"
         << "  q     — выход\n";
    cout << "Поле генерируется после первого открытия клетки!\n\n";

    ConsoleRenderer* cr = dynamic_cast<ConsoleRenderer*>(renderer_.get());
    if (cr) cr->render(*board_);

    string cmd;
    while (!board_->isGameOver()) {
        cout << "\nКоманда (o/f/q): ";
        cin >> cmd;

        if (cmd == "q") break;

        if (cmd == "o" || cmd == "f") {
            int x, y;
            cin >> x >> y;

            if (!cin) {
                cin.clear();
                cin.ignore(10000, '\n');
                cout << "Некорректный ввод.\n";
                continue;
            }

            if (cmd == "o") {
                board_->openCell(x, y);
            } else {
                board_->toggleFlag(x, y);
            }

            if (cr) cr->render(*board_);
        } else {
            cout << "Неизвестная команда.\n";
        }
    }

    if (board_->isGameOver()) {
        cout << "\nИтог: ";
        if (board_->state() == GameState::Won) {
            cout << "победа!\n";
        } else {
            cout << "поражение.\n";
        }
        cout << "Найдено мин: " << board_->countCorrectFlags()
             << " из " << board_->totalMines() << "\n";
    }
}

void MinesweeperGame::runDemo() {
    cout << "\n=== Демонстрационный запуск (вариант 5) ===\n";
    cout << "Уровень: " << config_.name << "\n\n";

    ConsoleRenderer* cr = dynamic_cast<ConsoleRenderer*>(renderer_.get());

    // Первый ход в центре: откладывает генерацию и гарантирует безопасность
    int cx = config_.rows / 2;
    int cy = config_.cols / 2;

    cout << "Ход 1: открываем клетку (" << cx << ", " << cy << ")\n";
    board_->openCell(cx, cy);
    if (cr) cr->render(*board_);

    bool flagged = false;
    for (int r = 0; r < config_.rows && !flagged; ++r) {
        for (int c = 0; c < config_.cols && !flagged; ++c) {
            if (board_->cellAt(r, c).type() == CellType::Hidden) {
                cout << "\nХод 2: ставим флаг в (" << r << ", " << c << ")\n";
                board_->toggleFlag(r, c);
                flagged = true;
            }
        }
    }

    if (cr) cr->render(*board_);

    if (!board_->isGameOver()) {
        for (int r = 0; r < config_.rows && !board_->isGameOver(); ++r) {
            for (int c = 0; c < config_.cols && !board_->isGameOver(); ++c) {
                if (board_->cellAt(r, c).type() == CellType::Hidden) {
                    cout << "\nХод 3: открываем клетку (" << r << ", " << c << ")\n";
                    board_->openCell(r, c);
                    if (cr) cr->render(*board_);
                    break;
                }
            }
        }
    }

    cout << "\nСостояние игры: ";
    if (board_->state() == GameState::Won) cout << "ПОБЕДА\n";
    else if (board_->state() == GameState::Lost) cout << "ПОРАЖЕНИЕ\n";
    else cout << "В процессе\n";
}