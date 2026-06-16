//
// Created by cuzzi on 6/16/26.
//

#ifndef INC_2D_ENGINE_TILEMAP_H
#define INC_2D_ENGINE_TILEMAP_H

#include <vector>
#include <SDL3/SDL.h>
#include "Tile.h"
#include "../graphics/Renderer.h"

class TileMap {
public:
    int width    = 0;   // columns
    int height   = 0;   // rows
    int tileSize = 32;

    std::vector<Tile> tiles; // row-major: tiles[y * width + x]

    void loadDefault(int cols, int rows);

    // Renderer already knows the camera offset — pass world coords directly.
    void render(Renderer& renderer) const;

    // Returns true if the world-space rect overlaps any solid tile.
    bool collides(const SDL_FRect& rect) const;

    Tile* getTile(int col, int row);

private:
    int toCol(float worldX) const { return static_cast<int>(worldX) / tileSize; }
    int toRow(float worldY) const { return static_cast<int>(worldY) / tileSize; }
};

#endif //INC_2D_ENGINE_TILEMAP_H