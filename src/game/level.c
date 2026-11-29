#include "level.h"

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int level_init(Level *level, int width, int depth)
{
    int is_valid;

    is_valid = 0;

    level->width = width;
    level->depth = depth;

    if (width > 0 && depth > 0)
    {
        level->cells = (uint8_t*)calloc(width * depth , sizeof(uint8_t));

        if (level->cells == NULL)
        {
            printf("Could not allocate memory for level.cells\n");
        }
        else
        {
            is_valid = 1;
        }
    }

    return is_valid;
}

void level_shutdown(Level *level)
{
    if (level->cells != NULL)
    {
        free(level->cells);
        level->cells = NULL;
    }
}

int level_get_cell(const Level *level, int x, int z)
{
    uint8_t cell;

    cell = CELL_BRICK;

    if (x > -1 && x < level->width && z > -1 && z < level->depth)
    {
        cell = level->cells[z * level->width + x];
    }

    return cell;
}

void level_set_cell(Level *level, int x, int z, int cell)
{
    if (x > -1 && x < level->width && z > -1 && z < level->depth)
    {
        level->cells[z * level->width + x] = cell;
    }
}

int level_is_walkable(const Level *level, float x, float z, float radius)
{
    int is_walkable, min_x, max_x, min_z, max_z;

    is_walkable = 1;
    min_x = (int)floorf(x - radius);
    max_x = (int)floorf(x + radius);
    min_z = (int)floorf(z - radius);
    max_z = (int)floorf(z + radius);

    if (level_get_cell(level, min_x, min_z) != CELL_FLOOR ||
        level_get_cell(level, min_x, max_z) != CELL_FLOOR ||
        level_get_cell(level, max_x, min_z) != CELL_FLOOR ||
        level_get_cell(level, max_x, max_z) != CELL_FLOOR)
    {
        is_walkable = 0;
    }

    return is_walkable;
}
