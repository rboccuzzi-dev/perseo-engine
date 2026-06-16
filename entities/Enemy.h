//
// Created by cuzzi on 6/16/26.
//

#ifndef INC_2D_ENGINE_ENEMY_H
#define INC_2D_ENGINE_ENEMY_H

#include "Entity.h"

class Enemy : public Entity {
public:
    float speed = 80.0f;

    // Target position to chase (usually the player)
    float targetX = 0.0f;
    float targetY = 0.0f;

    void update(float dt) override;
    void render(SDL_Renderer* renderer) override;
};

#endif //INC_2D_ENGINE_ENEMY_H