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

// angle in radians
// forward_amount and right_amount are the distance per frame
void game_update(Game *game, float forward_amount, float right_amount, float delta_yaw, float delta_pitch);
