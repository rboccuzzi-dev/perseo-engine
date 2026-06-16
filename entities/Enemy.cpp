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

void Enemy::render(Renderer& renderer) {
    if (texture) {
        renderer.drawTexture(texture, x, y, w, h);
    } else {
        // Debug fallback: solid red rect
        renderer.drawRect(x, y, w, h, 220, 50, 50);
    }
}