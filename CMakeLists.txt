cmake_minimum_required(VERSION 4.3)

project(Shooter C)

set(CMAKE_C_STANDARD 17)

find_package(SDL2 REQUIRED)

add_executable(Shooter
        main.c
        timer.h
        timer.c
        fps_counter.h
        fps_counter.c
        framebuffer.h
        framebuffer.c
        app.h
        app.c)

target_include_directories(Shooter PRIVATE ${SDL2_INCLUDE_DIRS})

target_link_libraries(Shooter PRIVATE ${SDL2_LIBRARIES})

target_compile_options(Shooter PRIVATE -Wall -Wextra)
