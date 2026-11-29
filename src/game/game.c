#include "game.h"

#include <stdio.h>

#define TEST_TEXTURE_PATH "../assets/test_texture.png"
#define CAMERA_START_X 5.5f
#define CAMERA_START_Y 0.5f
#define CAMERA_START_Z 8.5f
#define CAMERA_START_PITCH 0.0f
#define CAMERA_START_YAW 0.0f
#define PILLAR_STEP 3
#define CELL_HALF 0.5f
#define ROOM_SIZE 10
#define PLAYER_RADIUS 0.25f

static void game_fill_test_room(Level *level)
{
    int x, z;

    for (z = 0; z < level->depth; z++)
    {
        for (x = 0; x < level->width; x++)
        {
            level_set_cell(level, x, z, CELL_FLOOR);

            if (x == 0 || z == 0 || x == ROOM_SIZE - 1 || z == ROOM_SIZE - 1)
            {
                level_set_cell(level, x, z, CELL_BRICK);
            }

            if (x % PILLAR_STEP == 0 && z % PILLAR_STEP == 0)
            {
                level_set_cell(level, x, z, CELL_METAL);
            }
        }
    }
}

// game must be after memset
static int game_build_test_room(Game *game)
{
    Vector3 center, half_size;
    uint32_t colors[6];
    int x, z, i, is_valid;

    is_valid = 1;
    half_size = vector3_make(CELL_HALF, CELL_HALF, CELL_HALF);

    game_fill_test_room(&game->level);

    for (i = 0; i < 6; i++)
    {
        colors[i] = 0xFFFFFFFFu;
    }

    if (mesh_init(&game->mesh))
    {
        for (z = 0; z < game->level.depth && is_valid; z++)
        {
            for (x = 0; x < game->level.width && is_valid; x++)
            {
                center = vector3_make((float)x + CELL_HALF, -CELL_HALF, (float)z + CELL_HALF);
                if (!mesh_add_box(&game->mesh, center, half_size, colors))
                {
                    printf("app_build_test_room: could not add box\n");
                    is_valid = 0;
                }

                if (is_valid && level_get_cell(&game->level, x, z) != CELL_FLOOR)
                {
                    center = vector3_make((float)x + CELL_HALF, CELL_HALF, (float)z + CELL_HALF);
                    if (!mesh_add_box(&game->mesh, center, half_size, colors))
                    {
                        printf("app_build_test_room: could not add box\n");
                        is_valid = 0;
                    }
                }
            }
        }
    }
    else
    {
        is_valid = 0;
    }

    return is_valid;
}

int game_init(Game *game)
{
    Vector3 position;
    int is_valid;

    is_valid = 1;

    is_valid = level_init(&game->level, ROOM_SIZE, ROOM_SIZE);

    if (is_valid)
    {
        is_valid = mesh_init(&game->mesh);
    }

    if (is_valid)
    {
        is_valid = game_build_test_room(game);
    }

    if (is_valid)
    {
        is_valid = texture_init_from_file(&game->texture, TEST_TEXTURE_PATH);
    }

    if (is_valid)
    {
        position = vector3_make(CAMERA_START_X, CAMERA_START_Y, CAMERA_START_Z);
        game->camera = camera_make(position, CAMERA_START_YAW, CAMERA_START_PITCH);
    }

    return is_valid;
}

void game_shutdown(Game *game)
{
    texture_shutdown(&game->texture);
    mesh_shutdown(&game->mesh);
    level_shutdown(&game->level);
}

void game_update(Game *game, float forward_amount, float right_amount, float delta_yaw, float delta_pitch)
{
    Vector3 old_position, new_position;

    camera_look(&game->camera, delta_yaw, delta_pitch);
    old_position = game->camera.position;

    camera_move(&game->camera, forward_amount, right_amount);
    new_position = game->camera.position;
    game->camera.position = old_position;

    if (level_is_walkable(&game->level, new_position.x, old_position.z, PLAYER_RADIUS))
    {
        game->camera.position.x = new_position.x;
    }

    if (level_is_walkable(&game->level, game->camera.position.x, new_position.z, PLAYER_RADIUS))
    {
        game->camera.position.z = new_position.z;
    }
}
