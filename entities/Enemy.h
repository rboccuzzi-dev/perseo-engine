//
// Created by cuzzi on 6/16/26.
//

#ifndef INC_2D_ENGINE_ENEMY_H
#define INC_2D_ENGINE_ENEMY_H

class Entity {
    public:
    float x;
    float y;

    virtual void update(float dt);
    virtual void render();
};

#endif //INC_2D_ENGINE_ENEMY_H
