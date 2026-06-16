//
// Created by cuzzi on 6/16/26.
//

#ifndef INC_2D_ENGINE_INPUT_H
#define INC_2D_ENGINE_INPUT_H

#include "SDL3/SDL_scancode.h"


class Input {
public:
    bool isKeyDown(SDL_Scancode key);
};


#endif //INC_2D_ENGINE_INPUT_H
