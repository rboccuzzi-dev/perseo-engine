cmake_minimum_required(VERSION 3.20)
project(2d_engine)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_subdirectory(vendored/SDL EXCLUDE_FROM_ALL)

# SDL_image — only PNG and JPG, everything else off
set(SDLIMAGE_VENDORED    ON  CACHE BOOL "" FORCE)  # use bundled libpng/zlib
set(SDLIMAGE_AVIF        OFF CACHE BOOL "" FORCE)
set(SDLIMAGE_BMP         ON  CACHE BOOL "" FORCE)
set(SDLIMAGE_GIF         OFF CACHE BOOL "" FORCE)
set(SDLIMAGE_JPG         ON  CACHE BOOL "" FORCE)
set(SDLIMAGE_JXL         OFF CACHE BOOL "" FORCE)
set(SDLIMAGE_LBM         OFF CACHE BOOL "" FORCE)
set(SDLIMAGE_PCX         OFF CACHE BOOL "" FORCE)
set(SDLIMAGE_PNG         ON  CACHE BOOL "" FORCE)
set(SDLIMAGE_PNM         OFF CACHE BOOL "" FORCE)
set(SDLIMAGE_QOI         OFF CACHE BOOL "" FORCE)
set(SDLIMAGE_SVG         OFF CACHE BOOL "" FORCE)
set(SDLIMAGE_TGA         OFF CACHE BOOL "" FORCE)
set(SDLIMAGE_TIF         OFF CACHE BOOL "" FORCE)
set(SDLIMAGE_WEBP        OFF CACHE BOOL "" FORCE)
set(SDLIMAGE_XCF         OFF CACHE BOOL "" FORCE)
set(SDLIMAGE_XPM         OFF CACHE BOOL "" FORCE)
set(SDLIMAGE_XV          OFF CACHE BOOL "" FORCE)
add_subdirectory(vendored/SDL_image EXCLUDE_FROM_ALL)

add_executable(2d_engine
        main.cpp

        # Core
        core/Engine.cpp
        core/Engine.h
        core/Game.cpp
        core/Game.h
        core/Input.cpp
        core/Input.h

        # Entities
        entities/Entity.h
        entities/Player.cpp
        entities/Player.h
        entities/Enemy.cpp
        entities/Enemy.h

        # World
        world/TileMap.cpp
        world/TileMap.h
        world/Tile.h
        world/Camera.cpp
        world/Camera.h

        # Graphics
        graphics/Renderer.cpp
        graphics/Renderer.h
        graphics/TextureManager.cpp
        graphics/TextureManager.h

        # Physics (stub)
        physics/Collider.h
        physics/Physics.cpp
)

target_link_libraries(2d_engine PRIVATE
        SDL3::SDL3-shared
        SDL3_image::SDL3_image-shared
)

target_include_directories(2d_engine PRIVATE
        vendored/SDL/include
        vendored/SDL_image/include
)