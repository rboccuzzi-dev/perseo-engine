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

void TileMap::render(SDL_Renderer* renderer, float camX, float camY) const {
    for (int row = 0; row < height; ++row) {
        for (int col = 0; col < width; ++col) {
            const Tile& t = tiles[row * width + col];

            SDL_FRect rect {
                col * tileSize - camX,
                row * tileSize - camY,
                static_cast<float>(tileSize),
                static_cast<float>(tileSize)
            };

            if (t.solid) {
                SDL_SetRenderDrawColor(renderer, 80, 80, 80, 255);
                SDL_RenderFillRect(renderer, &rect);
            } else {
                SDL_SetRenderDrawColor(renderer, 40, 40, 40, 255);
                SDL_RenderFillRect(renderer, &rect);
            }

            // Grid lines for debugging
            SDL_SetRenderDrawColor(renderer, 30, 30, 30, 255);
            SDL_RenderRect(renderer, &rect);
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