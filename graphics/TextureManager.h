//
// Created by cuzzi on 6/16/26.
//

#ifndef INC_2D_ENGINE_TEXTUREMANAGER_H
#define INC_2D_ENGINE_TEXTUREMANAGER_H

#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <string>
#include <unordered_map>

// Loads and caches SDL_Texture* by filepath.
// Supports PNG, JPG, BMP, and any format SDL_image handles.
// All textures are freed automatically on destruction.
//
// Usage:
//   SDL_Texture* t = textures.load(sdlRenderer, "assets/player.png");
class TextureManager {
public:
    TextureManager() = default;
    ~TextureManager();
    TextureManager(const TextureManager&)            = delete;
    TextureManager& operator=(const TextureManager&) = delete;

    // Returns cached texture if already loaded, otherwise loads from disk.
    // Returns nullptr on failure (logs via SDL_Log).
    SDL_Texture* load(SDL_Renderer* renderer, const std::string& path);

    // Explicitly evict one texture from the cache and free it.
    void unload(const std::string& path);

    // Free everything — called automatically by destructor.
    void clear();

private:
    std::unordered_map<std::string, SDL_Texture*> cache;
};

#endif //INC_2D_ENGINE_TEXTUREMANAGER_H