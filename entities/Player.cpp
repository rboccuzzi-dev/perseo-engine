//
// Created by cuzzi on 6/16/26.
//

#include "Player.h"
#include <cmath>

void Player::setInput(float inputX, float inputY) {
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
    // Movement applied by Game::resolveMapCollision (axis-separated).
    (void)dt;
}

void Player::render(Renderer& renderer) {
    if (texture) {
        renderer.drawTexture(texture, x, y, w, h);
    } else {
        // Debug fallback: solid blue rect
        renderer.drawRect(x, y, w, h, 50, 180, 255);
    }
}