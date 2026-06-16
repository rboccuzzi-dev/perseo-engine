//
// Created by cuzzi on 6/16/26.
//

#include "TextureManager.h"

TextureManager::~TextureManager() {
    clear();
}

SDL_Texture* TextureManager::load(SDL_Renderer* renderer, const std::string& path) {
    auto it = cache.find(path);
    if (it != cache.end()) return it->second;

    // IMG_LoadTexture handles PNG, JPG, BMP, etc. in one call
    SDL_Texture* texture = IMG_LoadTexture(renderer, path.c_str());
    if (!texture) {
        SDL_Log("TextureManager: failed to load '%s': %s", path.c_str(), SDL_GetError());
        return nullptr;
    }

    cache[path] = texture;
    SDL_Log("TextureManager: loaded '%s'", path.c_str());
    return texture;
}

void TextureManager::unload(const std::string& path) {
    auto it = cache.find(path);
    if (it == cache.end()) return;
    SDL_DestroyTexture(it->second);
    cache.erase(it);
}

void TextureManager::clear() {
    for (auto& [path, tex] : cache) {
        SDL_DestroyTexture(tex);
    }
    cache.clear();
}