#pragma once

#ifdef USE_SFML

#include <SFML/Graphics.hpp>
#include <array>

class TextureManager {
    std::array<sf::Texture, 12> textures_;

    TextureManager();
    void generateAll();
    void generateHidden();
    void generateFlagged();
    void generateEmpty();
    void generateNumbers();
    void generateMine();
    void drawDigit(sf::Image& img, int digit, sf::Color color);

public:
    static TextureManager& instance();

    const sf::Texture& get(int id) const;
};

#endif