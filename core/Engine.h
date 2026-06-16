//
// Created by cuzzi on 6/16/26.
//

#ifndef INC_2D_ENGINE_ENGINE_H
#define INC_2D_ENGINE_ENGINE_H
#include "SDL3/SDL_render.h"
#include "SDL3/SDL_video.h"


class Engine {
public:
    bool init();
    void run();
    void shutdown();

private:
    bool running;

    SDL_Window* window;
    SDL_Renderer* renderer;

};


#endif //INC_2D_ENGINE_ENGINE_H
