//
// Created by cuzzi on 6/16/26.
//

#ifndef INC_2D_ENGINE_CAMERA_H
#define INC_2D_ENGINE_CAMERA_H

class Camera {
public:
    float x = 0.0f;
    float y = 0.0f;

    int screenWidth  = 800;
    int screenHeight = 600;

    // Smoothly follow a world-space point (center of a target entity)
    void follow(float targetX, float targetY, float dt, float lerpSpeed = 8.0f);

    // Clamp camera so it never shows outside the map bounds
    void clamp(int mapPixelWidth, int mapPixelHeight);

    // Convert a world position to screen position
    float toScreenX(float worldX) const { return worldX - x; }
    float toScreenY(float worldY) const { return worldY - y; }
};

#endif //INC_2D_ENGINE_CAMERA_H