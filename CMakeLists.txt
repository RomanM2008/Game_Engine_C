cmake_minimum_required(VERSION 4.3)

project(Shooter C)

set(CMAKE_C_STANDARD 17)

find_package(SDL2 REQUIRED)

add_executable(Shooter
        src/main.c
        src/timer.h
        src/timer.c
        src/fps_counter.h
        src/fps_counter.c
        src/framebuffer.h
        src/framebuffer.c
        src/app.h
        src/app.c
        src/vector.h
        src/vector.c
        src/matrix4.h
        src/matrix4.c
        src/raster.h
        src/raster.c
        src/color.h
        src/color.c
        src/draw.h
        src/draw.c
        src/mesh.h
        src/mesh.c
        src/texture.h
        src/texture.c
        src/clip.h
        src/clip.c
        src/fog.h
        src/fog.c
        src/light.h
        src/light.c
        src/camera.h
        src/camera.c
        src/input.h
        src/input.c)

target_include_directories(Shooter PRIVATE
        ${SDL2_INCLUDE_DIRS}
        "${CMAKE_CURRENT_SOURCE_DIR}/third_party"
)

target_link_libraries(Shooter PRIVATE ${SDL2_LIBRARIES})

target_compile_options(Shooter PRIVATE -Wall -Wextra -Werror -o2)
