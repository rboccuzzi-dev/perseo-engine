//
// Created by cuzzi on 6/16/26.
//

#ifndef INC_2D_ENGINE_TILEMAP_H
#define INC_2D_ENGINE_TILEMAP_H
#include <vector>

#include <SDL3/SDL.h>

#include "Tile.h"


class TileMap {
    public:
    int width, height;
    int tileSize;

    std::vector<Tile> tiles;
    void render(SDL_Renderer *renderer);
};


#endif //INC_2D_ENGINE_TILEMAP_H
