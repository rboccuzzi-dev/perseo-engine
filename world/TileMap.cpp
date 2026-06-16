//
// Created by cuzzi on 6/16/26.
//

#include "TileMap.h"
#include <algorithm>

void TileMap::loadDefault(int cols, int rows) {
    width  = cols;
    height = rows;
    tiles.assign(width * height, Tile{});

    for (int row = 0; row < height; ++row) {
        for (int col = 0; col < width; ++col) {
            bool border = (row == 0 || row == height - 1 ||
                           col == 0 || col == width  - 1);
            Tile& t = tiles[row * width + col];
            t.id    = border ? 1 : 0;
            t.solid = border;
        }
    }
}

void TileMap::render(Renderer& renderer) const {
    for (int row = 0; row < height; ++row) {
        for (int col = 0; col < width; ++col) {
            const Tile& t = tiles[row * width + col];
            float wx = static_cast<float>(col * tileSize);
            float wy = static_cast<float>(row * tileSize);
            float ts = static_cast<float>(tileSize);

            if (t.solid) {
                renderer.drawRect(wx, wy, ts, ts, 80, 80, 80);
            } else {
                renderer.drawRect(wx, wy, ts, ts, 40, 40, 40);
            }
            // Grid lines
            renderer.drawRectOutline(wx, wy, ts, ts, 30, 30, 30);
        }
    }
}

bool TileMap::collides(const SDL_FRect& rect) const {
    int colMin = std::max(0, toCol(static_cast<int>(rect.x)));
    int colMax = std::min(width  - 1, toCol(static_cast<int>(rect.x + rect.w)));
    int rowMin = std::max(0, toRow(static_cast<int>(rect.y)));
    int rowMax = std::min(height - 1, toRow(static_cast<int>(rect.y + rect.h)));

    for (int row = rowMin; row <= rowMax; ++row) {
        for (int col = colMin; col <= colMax; ++col) {
            if (tiles[row * width + col].solid) return true;
        }
    }
    return false;
}

Tile* TileMap::getTile(int col, int row) {
    if (col < 0 || col >= width || row < 0 || row >= height) return nullptr;
    return &tiles[row * width + col];
}