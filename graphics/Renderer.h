//
// Created by cuzzi on 6/16/26.
//

#ifndef INC_2D_ENGINE_RENDERER_H
#define INC_2D_ENGINE_RENDERER_H

#include <SDL3/SDL.h>
#include <string>
#include "TextureManager.h"

// Wraps SDL_Renderer* and the active camera offset.
// All draw calls are automatically offset by (camX, camY) so callers
// always work in world space — no manual coordinate conversion needed.
//
// Usage:
//   renderer.setCameraOffset(camera.x, camera.y);
//   renderer.drawTexture(texture, worldX, worldY, w, h);
//   renderer.drawRect(worldX, worldY, w, h, r, g, b);    // filled
//   renderer.drawRectOutline(worldX, worldY, w, h, r, g, b);
class Renderer {
public:
    // Does not own sdlRenderer — Engine owns it and passes it in each frame.
    void init(SDL_Renderer* sdlRenderer);

    // Call once per frame before any draw calls, with the current camera position.
    void setCameraOffset(float camX, float camY);

    // Clear the screen with a solid color.
    void clear(uint8_t r = 20, uint8_t g = 20, uint8_t b = 20);

    // Present the frame.
    void present();

    // Draw a texture at world-space (x, y) with size (w, h).
    // srcRect = nullptr means draw the whole texture.
    void drawTexture(SDL_Texture* texture,
                     float worldX, float worldY,
                     float w, float h,
                     const SDL_FRect* srcRect = nullptr);

    // Draw a filled rectangle in world space.
    void drawRect(float worldX, float worldY, float w, float h,
                  uint8_t r, uint8_t g, uint8_t b, uint8_t a = 255);

    // Draw a rectangle outline in world space.
    void drawRectOutline(float worldX, float worldY, float w, float h,
                         uint8_t r, uint8_t g, uint8_t b, uint8_t a = 255);

    // Access underlying SDL renderer (for SDL calls not wrapped here).
    SDL_Renderer* sdl() const { return sdlRenderer; }

    // Shared texture cache — entities call this to load their sprites.
    TextureManager textures;

private:
    SDL_Renderer* sdlRenderer = nullptr;
    float offsetX = 0.0f;
    float offsetY = 0.0f;

    // Convert world position to screen position.
    SDL_FRect toScreen(float worldX, float worldY, float w, float h) const;
};

#endif //INC_2D_ENGINE_RENDERER_H