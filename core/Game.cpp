//
// Created by cuzzi on 6/16/26.
//

#include "Game.h"

void Game::init(int screenW, int screenH) {
    // Map: 30 columns × 20 rows, 32px tiles → 960×640 world
    tileMap.loadDefault(30, 20);

    // Player starts in the center of the map
    player.x = (tileMap.width  * tileMap.tileSize) * 0.5f - player.w * 0.5f;
    player.y = (tileMap.height * tileMap.tileSize) * 0.5f - player.h * 0.5f;

    camera.screenWidth  = screenW;
    camera.screenHeight = screenH;

    // Spawn a couple of test enemies in the corners (inset from walls)
    spawnEnemy(64.0f,  64.0f);
    spawnEnemy(864.0f, 64.0f);
    spawnEnemy(64.0f,  544.0f);
}

void Game::update(float dt, const Input& input) {
    // --- Input → player velocity ---
    float ix = 0.0f, iy = 0.0f;
    if (input.isKeyDown(SDL_SCANCODE_W) || input.isKeyDown(SDL_SCANCODE_UP))    iy -= 1.0f;
    if (input.isKeyDown(SDL_SCANCODE_S) || input.isKeyDown(SDL_SCANCODE_DOWN))  iy += 1.0f;
    if (input.isKeyDown(SDL_SCANCODE_A) || input.isKeyDown(SDL_SCANCODE_LEFT))  ix -= 1.0f;
    if (input.isKeyDown(SDL_SCANCODE_D) || input.isKeyDown(SDL_SCANCODE_RIGHT)) ix += 1.0f;
    player.setInput(ix, iy);

    // --- Player update + collision ---
    player.update(dt);
    resolveMapCollision(player, dt);

    // --- Enemies update + collision ---
    for (auto& enemy : enemies) {
        enemy->targetX = player.x + player.w * 0.5f;
        enemy->targetY = player.y + player.h * 0.5f;
        enemy->update(dt);
        resolveMapCollision(*enemy, dt);
    }

    // --- Camera follows player center ---
    float cx = player.x + player.w * 0.5f;
    float cy = player.y + player.h * 0.5f;
    camera.follow(cx, cy, dt);
    camera.clamp(tileMap.width * tileMap.tileSize, tileMap.height * tileMap.tileSize);
}

void Game::render(SDL_Renderer* renderer) {
    tileMap.render(renderer, camera.x, camera.y);

    // Render enemies
    for (auto& enemy : enemies) {
        // Offset to screen space manually (renderer doesn't know about the camera)
        float origX = enemy->x;
        float origY = enemy->y;
        enemy->x = camera.toScreenX(origX);
        enemy->y = camera.toScreenY(origY);
        enemy->render(renderer);
        enemy->x = origX;
        enemy->y = origY;
    }

    // Render player
    {
        float origX = player.x;
        float origY = player.y;
        player.x = camera.toScreenX(origX);
        player.y = camera.toScreenY(origY);
        player.render(renderer);
        player.x = origX;
        player.y = origY;
    }
}

void Game::spawnEnemy(float x, float y) {
    auto e = std::make_unique<Enemy>();
    e->x = x;
    e->y = y;
    enemies.push_back(std::move(e));
}

// Axis-separated collision: move X, check, revert if stuck, then same for Y.
// This lets the entity slide along walls instead of getting ejected.
void Game::resolveMapCollision(Entity& entity, float dt) {
    // --- X axis ---
    entity.x += entity.vx * dt;
    if (tileMap.collides(entity.getRect())) {
        entity.x -= entity.vx * dt;  // revert
        entity.vx = 0.0f;
    }

    // --- Y axis ---
    entity.y += entity.vy * dt;
    if (tileMap.collides(entity.getRect())) {
        entity.y -= entity.vy * dt;  // revert
        entity.vy = 0.0f;
    }
}