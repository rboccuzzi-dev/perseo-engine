//
// Created by cuzzi on 6/16/26.
//

#include "Renderer.h"

void Renderer::init(SDL_Renderer* sdl) {
    sdlRenderer = sdl;
}

void Renderer::setCameraOffset(float camX, float camY) {
    offsetX = camX;
    offsetY = camY;
}

void Renderer::clear(uint8_t r, uint8_t g, uint8_t b) {
    SDL_SetRenderDrawColor(sdlRenderer, r, g, b, 255);
    SDL_RenderClear(sdlRenderer);
}

void Renderer::present() {
    SDL_RenderPresent(sdlRenderer);
}

SDL_FRect Renderer::toScreen(float worldX, float worldY, float w, float h) const {
    return { worldX - offsetX, worldY - offsetY, w, h };
}

void Renderer::drawTexture(SDL_Texture* texture,
                           float worldX, float worldY,
                           float w, float h,
                           const SDL_FRect* srcRect) {
    if (!texture) return;
    SDL_FRect dst = toScreen(worldX, worldY, w, h);
    SDL_RenderTexture(sdlRenderer, texture, srcRect, &dst);
}

void Renderer::drawRect(float worldX, float worldY, float w, float h,
                        uint8_t r, uint8_t g, uint8_t b, uint8_t a) {
    SDL_SetRenderDrawColor(sdlRenderer, r, g, b, a);
    SDL_FRect dst = toScreen(worldX, worldY, w, h);
    SDL_RenderFillRect(sdlRenderer, &dst);
}

void Renderer::drawRectOutline(float worldX, float worldY, float w, float h,
                               uint8_t r, uint8_t g, uint8_t b, uint8_t a) {
    SDL_SetRenderDrawColor(sdlRenderer, r, g, b, a);
    SDL_FRect dst = toScreen(worldX, worldY, w, h);
    SDL_RenderRect(sdlRenderer, &dst);
}