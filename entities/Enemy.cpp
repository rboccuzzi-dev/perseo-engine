//
// Created by cuzzi on 6/16/26.
//

#include "Enemy.h"
#include <cmath>

void Enemy::update(float dt) {
    float dx = targetX - x;
    float dy = targetY - y;
    float dist = std::sqrt(dx * dx + dy * dy);

    if (dist > 1.0f) {
        vx = (dx / dist) * speed;
        vy = (dy / dist) * speed;
    } else {
        vx = 0.0f;
        vy = 0.0f;
    }
    (void)dt;
}

void Enemy::render(SDL_Renderer* renderer) {
    SDL_SetRenderDrawColor(renderer, 220, 50, 50, 255);
    SDL_FRect rect = getRect();
    SDL_RenderFillRect(renderer, &rect);
}