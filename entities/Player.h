//
// Created by cuzzi on 6/16/26.
//

#ifndef INC_2D_ENGINE_PLAYER_H
#define INC_2D_ENGINE_PLAYER_H

#include "Entity.h"

class Player : public Entity {
public:
    float speed = 200.0f;

    void update(float dt) override;
    void render(SDL_Renderer* renderer) override;

    // Called by Game with input direction (-1, 0, or 1)
    void setInput(float inputX, float inputY);
};

#endif //INC_2D_ENGINE_PLAYER_H