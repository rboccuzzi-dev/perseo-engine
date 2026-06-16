//
// Created by cuzzi on 6/16/26.
//

#ifndef INC_2D_ENGINE_ENTITY_H
#define INC_2D_ENGINE_ENTITY_H

#include <SDL3/SDL.h>
#include "../graphics/Renderer.h"

class Entity {
public:
    float x = 0.0f;
    float y = 0.0f;
    float w = 32.0f;
    float h = 32.0f;

    // Frame velocity — set by subclass each update, read by collision resolution
    float vx = 0.0f;
    float vy = 0.0f;

    bool active = true;

    virtual void update(float dt) = 0;

    // Render receives the engine Renderer — work in world space, camera is handled.
    virtual void render(Renderer& renderer) = 0;

    virtual ~Entity() = default;

    SDL_FRect getRect() const {
        return { x, y, w, h };
    }
};

#endif //INC_2D_ENGINE_ENTITY_H