//
// Created by cuzzi on 6/16/26.
//

#ifndef INC_2D_ENGINE_GAME_H
#define INC_2D_ENGINE_GAME_H

#include <SDL3/SDL.h>
#include <vector>
#include <memory>

#include "../entities/Player.h"
#include "../entities/Enemy.h"
#include "../world/TileMap.h"
#include "../world/Camera.h"
#include "../graphics/Renderer.h"
#include "Input.h"

class Game {
public:
    // Renderer passed so Game can load textures during init.
    void init(int screenW, int screenH, Renderer& renderer);
    void update(float dt, const Input& input);
    void render(Renderer& renderer);

private:
    Player player;
    std::vector<std::unique_ptr<Enemy>> enemies;

    TileMap tileMap;
    Camera  camera;

    void resolveMapCollision(Entity& entity, float dt);
    void spawnEnemy(float x, float y);
};

#endif //INC_2D_ENGINE_GAME_H