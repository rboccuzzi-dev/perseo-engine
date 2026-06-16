//
// Created by cuzzi on 6/16/26.
//

#include "Engine.h"

bool Engine::init(const char* title, int w, int h) {
    screenW = w;
    screenH = h;

    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("SDL_Init failed: %s", SDL_GetError());
        return false;
    }

    window = SDL_CreateWindow(title, w, h, 0);
    if (!window) {
        SDL_Log("SDL_CreateWindow failed: %s", SDL_GetError());
        return false;
    }

    sdlRenderer = SDL_CreateRenderer(window, nullptr);
    if (!sdlRenderer) {
        SDL_Log("SDL_CreateRenderer failed: %s", SDL_GetError());
        return false;
    }

    renderer.init(sdlRenderer);
    game.init(screenW, screenH, renderer);

    running = true;
    return true;
}

void Engine::run() {
    constexpr float FIXED_DT  = 1.0f / 60.0f;
    constexpr float MAX_ACCUM = 0.25f;

    Uint64 freq  = SDL_GetPerformanceFrequency();
    Uint64 prev  = SDL_GetPerformanceCounter();
    float  accum = 0.0f;

    while (running) {
        Uint64 now     = SDL_GetPerformanceCounter();
        float  elapsed = static_cast<float>(now - prev) / static_cast<float>(freq);
        prev   = now;
        accum += elapsed;
        if (accum > MAX_ACCUM) accum = MAX_ACCUM;

        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) running = false;
            if (event.type == SDL_EVENT_KEY_DOWN &&
                event.key.scancode == SDL_SCANCODE_ESCAPE) running = false;
        }

        input.update();
        while (accum >= FIXED_DT) {
            game.update(FIXED_DT, input);
            accum -= FIXED_DT;
        }

        renderer.clear();
        game.render(renderer);
        renderer.present();
    }
}

void Engine::shutdown() {
    renderer.textures.clear();
    if (sdlRenderer) { SDL_DestroyRenderer(sdlRenderer); sdlRenderer = nullptr; }
    if (window)      { SDL_DestroyWindow(window);        window      = nullptr; }
    SDL_Quit();
}