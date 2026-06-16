//
// Created by cuzzi on 6/16/26.
//

#ifndef INC_2D_ENGINE_ENEMY_H
#define INC_2D_ENGINE_ENEMY_H

#include "Entity.h"

class Enemy : public Entity {
public:
    float speed = 80.0f;

    float targetX = 0.0f;
    float targetY = 0.0f;

    void update(float dt) override;
    void render(Renderer& renderer) override;

    void setTexture(SDL_Texture* tex) { texture = tex; }

private:
    SDL_Texture* texture = nullptr;
};

#endif //INC_2D_ENGINE_ENEMY_H