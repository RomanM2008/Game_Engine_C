# DOOM-Shooter

A small first-person shooter in C with its own software renderer. Everything you see is drawn on the CPU: SDL2 only opens the window, reads input and shows the finished frame.

This is a university course project, and it is still a work in progress.

## What's inside

- Software rasterizer with a depth buffer
- Perspective-correct texture mapping
- Near-plane clipping
- Linear distance fog
- Flat directional lighting
- Free-look camera with mouse and keyboard

Coming next: grid-based levels, hunting bots, procedural map generation, difficulty levels and a menu.

## Controls

| Key | Action |
|-----|--------|
| W A S D | Move |
| Mouse | Look around |
| Esc | Quit |

## Building

You need a C17 compiler, CMake and SDL2.

```sh
# macOS
brew install sdl2

# Debian / Ubuntu
sudo apt install libsdl2-dev
```

Then build in Release mode (a Debug build is many times slower, because the whole renderer runs on the CPU):

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

## Running

Run the game from inside the `build` folder, because the texture path is relative:

```sh
cd build
./Shooter
```

## Credits

- [SDL2](https://www.libsdl.org/) for the window and input
- [stb_image](https://github.com/nothings/stb) for loading images