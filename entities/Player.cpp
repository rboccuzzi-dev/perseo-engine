//
// Created by cuzzi on 6/16/26.
//

#include "Player.h"
#include <cmath>

void Player::setInput(float inputX, float inputY) {
    // Normalize diagonal movement so it isn't faster
    float len = std::sqrt(inputX * inputX + inputY * inputY);
    if (len > 0.0f) {
        vx = (inputX / len) * speed;
        vy = (inputY / len) * speed;
    } else {
        vx = 0.0f;
        vy = 0.0f;
    }
}

void Player::update(float dt) {
    // Movement is applied by Game::resolveMapCollision (axis-separated).
    // Nothing to do here beyond what setInput already set.
    (void)dt;
}

void Player::render(SDL_Renderer* renderer) {
    SDL_SetRenderDrawColor(renderer, 50, 180, 255, 255);
    SDL_FRect rect = getRect();
    SDL_RenderFillRect(renderer, &rect);
}