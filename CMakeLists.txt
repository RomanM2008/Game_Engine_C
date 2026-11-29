cmake_minimum_required(VERSION 4.3)

project(Shooter C)

set(CMAKE_C_STANDARD 17)

find_package(SDL2 REQUIRED)

add_executable(Shooter
        src/platform/main.c
        src/platform/timer.h
        src/platform/timer.c
        src/platform/fps_counter.h
        src/platform/fps_counter.c
        src/core/framebuffer.h
        src/core/framebuffer.c
        src/platform/app.h
        src/platform/app.c
        src/core/vector.h
        src/core/vector.c
        src/core/matrix4.h
        src/core/matrix4.c
        src/render/raster.h
        src/render/raster.c
        src/core/color.h
        src/core/color.c
        src/render/draw.h
        src/render/draw.c
        src/render/mesh.h
        src/render/mesh.c
        src/render/texture.h
        src/render/texture.c
        src/render/clip.h
        src/render/clip.c
        src/render/fog.h
        src/render/fog.c
        src/render/light.h
        src/render/light.c
        src/render/camera.h
        src/render/camera.c
        src/platform/input.h
        src/platform/input.c
        src/game/game.h
        src/game/game.c
        src/game/level.h
        src/game/level.c)

target_include_directories(Shooter PRIVATE
        ${SDL2_INCLUDE_DIRS}
        "${CMAKE_CURRENT_SOURCE_DIR}/third_party"
        "${CMAKE_CURRENT_DIR}/src/core"
        "${CMAKE_CURRENT_DIR}/src/render"
        "${CMAKE_CURRENT_DIR}/src/platform"
)

target_link_libraries(Shooter PRIVATE ${SDL2_LIBRARIES})

target_compile_options(Shooter PRIVATE -Wall -Wextra -Werror)
