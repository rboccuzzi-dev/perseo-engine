cmake_minimum_required(VERSION 4.2)
project(2d_engine)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")
set(CMAKE_CXX_STANDARD 20)

add_subdirectory(vendored/SDL EXCLUDE_FROM_ALL)

add_executable(2d_engine main.cpp
        graphics/Renderer.cpp
        graphics/Renderer.h
        graphics/TextureManager.cpp
        graphics/TextureManager.h
        core/Engine.cpp
        core/Engine.h
        core/Game.cpp
        core/Game.h
        entities/Entity.h
        entities/Player.h
        entities/Enemy.h
        world/TileMap.cpp
        world/TileMap.h
        world/Tile.h
        world/Camera.h
        physics/Collider.h
        physics/Physics.cpp
        core/Input.cpp
        core/Input.h
)

target_link_libraries(2d_engine PRIVATE SDL3::SDL3-shared)

target_include_directories(2d_engine PRIVATE vendored/SDL/include)