cmake_minimum_required(VERSION 3.20)
project(2d_engine)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_subdirectory(vendored/SDL EXCLUDE_FROM_ALL)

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
        entities/Player.cpp
        entities/Player.cpp
)

target_link_libraries(2d_engine PRIVATE SDL3::SDL3-shared)
target_include_directories(2d_engine PRIVATE vendored/SDL/include)