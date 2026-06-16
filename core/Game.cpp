//
// Created by cuzzi on 6/16/26.
//

#include "Game.h"

void Game::init(int screenW, int screenH, Renderer& renderer) {
    tileMap.loadDefault(30, 20);

    player.x = (tileMap.width  * tileMap.tileSize) * 0.5f - player.w * 0.5f;
    player.y = (tileMap.height * tileMap.tileSize) * 0.5f - player.h * 0.5f;

    // Load sprites — falls back to colored rect if file not found (see Entity::render)
    player.setTexture(renderer.textures.load(renderer.sdl(), "assets/player.bmp"));

    camera.screenWidth  = screenW;
    camera.screenHeight = screenH;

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
    camera.follow(player.x + player.w * 0.5f,
                  player.y + player.h * 0.5f, dt);
    camera.clamp(tileMap.width  * tileMap.tileSize,
                 tileMap.height * tileMap.tileSize);
}

void Game::render(Renderer& renderer) {
    // Tell the renderer where the camera is — all world-space draws are auto-offset.
    renderer.setCameraOffset(camera.x, camera.y);

    tileMap.render(renderer);

    for (auto& enemy : enemies) {
        enemy->render(renderer);
    }

    player.render(renderer);
}

void Game::spawnEnemy(float x, float y) {
    auto e = std::make_unique<Enemy>();
    e->x = x;
    e->y = y;
    enemies.push_back(std::move(e));
}

void Game::resolveMapCollision(Entity& entity, float dt) {
    entity.x += entity.vx * dt;
    if (tileMap.collides(entity.getRect())) {
        entity.x -= entity.vx * dt;
        entity.vx = 0.0f;
    }

    entity.y += entity.vy * dt;
    if (tileMap.collides(entity.getRect())) {
        entity.y -= entity.vy * dt;
        entity.vy = 0.0f;
    }
}