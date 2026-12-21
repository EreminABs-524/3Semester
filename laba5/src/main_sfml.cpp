#ifdef USE_SFML

#include "Difficulty.hpp"
#include "Game.hpp"
#include "TextureManager.hpp"

#include <SFML/Graphics.hpp>
#include <iostream>

using namespace std;

int main() {
    unique_ptr<IDifficultyStrategy> strategy = DifficultyFactory::create(1);
    DifficultyConfig cfg = strategy->getConfig();

    const int cellSize = 36;
    const int topPanel = 50;

    sf::RenderWindow window(
        sf::VideoMode(cfg.cols * cellSize, cfg.rows * cellSize + topPanel),
        "Lab 5 - Minesweeper (SFML, procedural textures)"
    );
    window.setFramerateLimit(60);

    // Инициализация процедурных текстур (Singleton)
    TextureManager& tm = TextureManager::instance();

    // Создаём игру без привязки к консольному рендереру
    Board board(cfg.rows, cfg.cols, cfg.mines);
    GameLogger logger;
    board.setObserver(&logger);

    // Заголовок/панель
    sf::Font font;
    bool fontLoaded = font.loadFromFile("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf");

    auto cellPos = [&](int r, int c) -> sf::Vector2f {
        return {static_cast<float>(c * cellSize),
                static_cast<float>(topPanel + r * cellSize)};
    };

    while (window.isOpen()) {
        sf::Event ev;
        while (window.pollEvent(ev)) {
            if (ev.type == sf::Event::Closed) {
                window.close();
            }

            if (ev.type == sf::Event::MouseButtonPressed && !board.isGameOver()) {
                int mx = ev.mouseButton.x;
                int my = ev.mouseButton.y - topPanel;

                if (my >= 0) {
                    int c = mx / cellSize;
                    int r = my / cellSize;

                    if (r >= 0 && r < board.rows() && c >= 0 && c < board.cols()) {
                        if (ev.mouseButton.button == sf::Mouse::Left) {
                            board.openCell(r, c);
                        } else if (ev.mouseButton.button == sf::Mouse::Right) {
                            board.toggleFlag(r, c);
                        }
                    }
                }
            }
        }

        window.clear(sf::Color(40, 44, 52));

        // Верхняя панель
        sf::RectangleShape panel(sf::Vector2f(window.getSize().x, topPanel));
        panel.setFillColor(sf::Color(30, 33, 40));
        window.draw(panel);

        if (fontLoaded) {
            sf::Text info;
            info.setFont(font);
            info.setCharacterSize(16);
            info.setFillColor(sf::Color::White);
            info.setPosition(10, 12);

            string status = "Mines: " + to_string(board.totalMines())
                          + " | Flags: " + to_string(board.flagsPlaced());

            if (board.state() == GameState::Won) status += " | YOU WIN!";
            else if (board.state() == GameState::Lost) status += " | GAME OVER";

            info.setString(status);
            window.draw(info);
        }

        // Отрисовка поля полиморфно через Cells::textureId()
        for (int r = 0; r < board.rows(); ++r) {
            for (int c = 0; c < board.cols(); ++c) {
                const Cells& cell = board.cellAt(r, c);

                sf::Sprite sprite(tm.get(cell.textureId()));
                sprite.setPosition(cellPos(r, c));
                window.draw(sprite);
            }
        }

        window.display();
    }

    return 0;
}

#endif