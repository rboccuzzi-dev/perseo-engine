//
// Created by cuzzi on 6/16/26.
//

#ifndef INC_2D_ENGINE_INPUT_H
#define INC_2D_ENGINE_INPUT_H

#include <SDL3/SDL.h>

class Input {
public:
    // Call once per frame before any isKey* queries
    void update();

    // True every frame the key is held
    bool isKeyDown(SDL_Scancode key) const;

    // True only on the frame the key was first pressed
    bool isKeyJustPressed(SDL_Scancode key) const;

private:
    const bool* currentKeys = nullptr;
    bool prevKeys[SDL_SCANCODE_COUNT] = {};
};

#endif //INC_2D_ENGINE_INPUT_H