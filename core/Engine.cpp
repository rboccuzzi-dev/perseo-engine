//
// Created by cuzzi on 6/16/26.
//

#include "Engine.h"
#include <SDL3/SDL.h>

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

    renderer = SDL_CreateRenderer(window, nullptr);
    if (!renderer) {
        SDL_Log("SDL_CreateRenderer failed: %s", SDL_GetError());
        return false;
    }

    game.init(screenW, screenH);
    running = true;
    return true;
}

void Engine::run() {
    // Fixed-timestep loop
    // Logic runs at a fixed 60 Hz; rendering happens every frame.
    constexpr float FIXED_DT  = 1.0f / 60.0f;
    constexpr float MAX_ACCUM = 0.25f;   // prevent spiral-of-death

    Uint64 freq    = SDL_GetPerformanceFrequency();
    Uint64 prev    = SDL_GetPerformanceCounter();
    float  accum   = 0.0f;

    while (running) {
        // --- Calculate elapsed time ---
        Uint64 now     = SDL_GetPerformanceCounter();
        float  elapsed = static_cast<float>(now - prev) / static_cast<float>(freq);
        prev   = now;
        accum += elapsed;
        if (accum > MAX_ACCUM) accum = MAX_ACCUM;

        // --- Events ---
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) running = false;
            if (event.type == SDL_EVENT_KEY_DOWN &&
                event.key.scancode == SDL_SCANCODE_ESCAPE) running = false;
        }

        // --- Update (fixed steps) ---
        input.update();
        while (accum >= FIXED_DT) {
            game.update(FIXED_DT, input);
            accum -= FIXED_DT;
        }

        // --- Render ---
        SDL_SetRenderDrawColor(renderer, 20, 20, 20, 255);
        SDL_RenderClear(renderer);
        game.render(renderer);
        SDL_RenderPresent(renderer);
    }
}

void Engine::shutdown() {
    if (renderer) { SDL_DestroyRenderer(renderer); renderer = nullptr; }
    if (window)   { SDL_DestroyWindow(window);     window   = nullptr; }
    SDL_Quit();
}