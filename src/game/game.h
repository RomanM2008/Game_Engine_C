#pragma once

#include "../render/camera.h"
#include "../render/mesh.h"
#include "../render/texture.h"
#include "level.h"

typedef struct Game
{
    Camera camera;
    Mesh mesh;
    Texture texture;
    Level level;
} Game;

// use memset before init
// 1 if success and 0 if fail
int game_init(Game *game);

// works correctly on partly inited object
void game_shutdown(Game *game);
