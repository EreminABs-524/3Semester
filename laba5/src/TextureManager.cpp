#ifdef USE_SFML

#include "TextureManager.hpp"

using namespace sf;
using namespace std;

TextureManager::TextureManager() {
    generateAll();
}

TextureManager& TextureManager::instance() {
    static TextureManager mgr;
    return mgr;
}

const Texture& TextureManager::get(int id) const {
    return textures_[id];
}

void TextureManager::generateAll() {
    generateHidden();
    generateFlagged();
    generateEmpty();
    generateNumbers();
    generateMine();
}

void TextureManager::generateHidden() {
    Image img;
    img.create(32, 32, Color(160, 160, 160));

    for (int i = 0; i < 32; ++i) {
        for (int j = 0; j < 32; ++j) {
            if (i < 3 || j < 3) img.setPixel(i, j, Color(225, 225, 225));
            if (i >= 29 || j >= 29) img.setPixel(i, j, Color(110, 110, 110));
        }
    }

    textures_[0].loadFromImage(img);
    textures_[1].loadFromImage(img); // база для флага
}

void TextureManager::generateFlagged() {
    Image img = textures_[0].copyToImage();

    // Флагшток
    for (int y = 6; y <= 25; ++y) {
        img.setPixel(15, y, Color(40, 40, 40));
        img.setPixel(16, y, Color(40, 40, 40));
    }
    // Основание
    for (int x = 10; x <= 21; ++x) {
        img.setPixel(x, 25, Color(40, 40, 40));
        img.setPixel(x, 26, Color(40, 40, 40));
    }
    // Красный флажок
    for (int y = 7; y <= 15; ++y) {
        int width = 15 - (y - 7);
        for (int x = 16; x <= 16 + width; ++x) {
            img.setPixel(x, y, Color(210, 30, 30));
        }
    }

    textures_[1].loadFromImage(img);
}

void TextureManager::generateEmpty() {
    Image img;
    img.create(32, 32, Color(215, 215, 215));

    for (int i = 0; i < 32; ++i) {
        img.setPixel(i, 0, Color(180, 180, 180));
        img.setPixel(0, i, Color(180, 180, 180));
    }

    textures_[2].loadFromImage(img);
}

void TextureManager::drawDigit(Image& img, int digit, Color color) {
    // Простой 5x7 пиксельный шрифт для цифр 1..8
    static const int font[9][7][5] = {
        // 0 (не используется)
        {{0,0,0,0,0},{0,0,0,0,0},{0,0,0,0,0},{0,0,0,0,0},
         {0,0,0,0,0},{0,0,0,0,0},{0,0,0,0,0}},
        // 1
        {{0,0,1,0,0},{0,1,1,0,0},{0,0,1,0,0},{0,0,1,0,0},
         {0,0,1,0,0},{0,0,1,0,0},{0,1,1,1,0}},
        // 2
        {{0,1,1,1,0},{1,0,0,0,1},{0,0,0,0,1},{0,0,1,1,0},
         {0,1,0,0,0},{1,0,0,0,0},{1,1,1,1,1}},
        // 3
        {{0,1,1,1,0},{1,0,0,0,1},{0,0,0,0,1},{0,0,1,1,0},
         {0,0,0,0,1},{1,0,0,0,1},{0,1,1,1,0}},
        // 4
        {{0,0,0,1,0},{0,0,1,1,0},{0,1,0,1,0},{1,0,0,1,0},
         {1,1,1,1,1},{0,0,0,1,0},{0,0,0,1,0}},
        // 5
        {{1,1,1,1,1},{1,0,0,0,0},{1,1,1,1,0},{0,0,0,0,1},
         {0,0,0,0,1},{1,0,0,0,1},{0,1,1,1,0}},
        // 6
        {{0,1,1,1,0},{1,0,0,0,0},{1,0,0,0,0},{1,1,1,1,0},
         {1,0,0,0,1},{1,0,0,0,1},{0,1,1,1,0}},
        // 7
        {{1,1,1,1,1},{0,0,0,0,1},{0,0,0,1,0},{0,0,1,0,0},
         {0,1,0,0,0},{0,1,0,0,0},{0,1,0,0,0}},
        // 8
        {{0,1,1,1,0},{1,0,0,0,1},{1,0,0,0,1},{0,1,1,1,0},
         {1,0,0,0,1},{1,0,0,0,1},{0,1,1,1,0}}
    };

    const int scale = 3;
    const int startX = 8;
    const int startY = 6;

    for (int row = 0; row < 7; ++row) {
        for (int col = 0; col < 5; ++col) {
            if (font[digit][row][col]) {
                for (int dy = 0; dy < scale; ++dy) {
                    for (int dx = 0; dx < scale; ++dx) {
                        img.setPixel(startX + col * scale + dx,
                                     startY + row * scale + dy, color);
                    }
                }
            }
        }
    }
}

void TextureManager::generateNumbers() {
    const Color colors[9] = {
        Color::Transparent,
        Color(0, 0, 200),      // 1
        Color(0, 140, 0),      // 2
        Color(200, 0, 0),      // 3
        Color(0, 0, 130),      // 4
        Color(130, 0, 0),      // 5
        Color(0, 140, 140),    // 6
        Color(0, 0, 0),        // 7
        Color(90, 90, 90)      // 8
    };

    for (int n = 1; n <= 8; ++n) {
        Image img = textures_[2].copyToImage();
        drawDigit(img, n, colors[n]);
        textures_[2 + n].loadFromImage(img);
    }
}

void TextureManager::generateMine() {
    Image img = textures_[2].copyToImage();

    for (int y = 0; y < 32; ++y) {
        for (int x = 0; x < 32; ++x) {
            int dx = x - 16;
            int dy = y - 16;
            int dist2 = dx * dx + dy * dy;

            if (dist2 <= 81) {
                img.setPixel(x, y, Color(20, 20, 20));
            }
            if (dist2 <= 16) {
                img.setPixel(x, y, Color(240, 240, 240));
            }
        }
    }

    // Шипы мины
    for (int i = 5; i <= 26; ++i) {
        img.setPixel(16, i, Color(20, 20, 20));
        img.setPixel(i, 16, Color(20, 20, 20));
        img.setPixel(i, i, Color(20, 20, 20));
        img.setPixel(i, 31 - i, Color(20, 20, 20));
    }

    textures_[11].loadFromImage(img);
}

#endif