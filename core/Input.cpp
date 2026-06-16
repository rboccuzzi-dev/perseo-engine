//
// Created by cuzzi on 6/16/26.
//

#include "Input.h"
#include <cstring>

void Input::update() {
    // Snapshot previous frame before fetching new state
    if (currentKeys) {
        std::memcpy(prevKeys, currentKeys, SDL_SCANCODE_COUNT * sizeof(bool));
    }
    currentKeys = SDL_GetKeyboardState(nullptr);
}

bool Input::isKeyDown(SDL_Scancode key) const {
    if (!currentKeys) return false;
    return currentKeys[key];
}

bool Input::isKeyJustPressed(SDL_Scancode key) const {
    if (!currentKeys) return false;
    return currentKeys[key] && !prevKeys[key];
}