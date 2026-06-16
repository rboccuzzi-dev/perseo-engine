//
// Created by cuzzi on 6/16/26.
//

#ifndef INC_2D_ENGINE_ENGINE_H
#define INC_2D_ENGINE_ENGINE_H

#include <SDL3/SDL.h>
#include "../graphics/Renderer.h"
#include "Game.h"
#include "Input.h"

class Engine {
public:
    bool init(const char* title = "2D Engine", int w = 800, int h = 600);
    void run();
    void shutdown();

private:
    bool running = false;

    SDL_Window*   window   = nullptr;
    SDL_Renderer* sdlRenderer = nullptr;

    Renderer renderer;  // engine-owned, shared with Game
    Game     game;
    Input    input;

    int screenW = 800;
    int screenH = 600;
};

#endif //INC_2D_ENGINE_ENGINE_H