#include "level.h"

#include "../render/mesh.h"

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WALL_HEIGHT 1.0f
#define FACE_COLOR 0xFFFFFFFFu

static int level_add_floor(Mesh *mesh, int x, int z)
{
    Vector3 p0, p1, p2, p3;
    float x0, x1, z0, z1;
    int is_valid;

    x0 = (float)x;
    x1 = x0 + 1.0f;
    z0 = (float)z;
    z1 = z0 + 1.0f;

    p0 = vector3_make(x0, 0.0f, z1);
    p1 = vector3_make(x1, 0.0f, z1);
    p2 = vector3_make(x1, 0.0f, z0);
    p3 = vector3_make(x0, 0.0f, z0);

    is_valid = mesh_add_quad(mesh, p0, p1, p2, p3, FACE_COLOR);

    return is_valid;
}

static int level_add_wall_face(Mesh *mesh, int x, int z, int dx, int dz)
{
    Vector3 p0, p1, p2, p3;
    float x0, x1, z0, z1, y0, y1;
    int is_valid;

    is_valid = 1;
    x0 = (float)x;
    x1 = x0 + 1.0f;
    z0 = (float)z;
    z1 = z0 + 1.0f;
    y0 = 0.0f;
    y1 = WALL_HEIGHT;

    if (dz == 1)
    {
        p0 = vector3_make(x0, y0, z1);
        p1 = vector3_make(x1, y0, z1);
        p2 = vector3_make(x1, y1, z1);
        p3 = vector3_make(x0, y1, z1);
    }
    else
        if (dz == -1)
        {
            p0 = vector3_make(x1, y0, z0);
            p1 = vector3_make(x0, y0, z0);
            p2 = vector3_make(x0, y1, z0);
            p3 = vector3_make(x1, y1, z0);
        }
        else
            if (dx == 1)
            {
                p0 = vector3_make(x1, y0, z1);
                p1 = vector3_make(x1, y0, z0);
                p2 = vector3_make(x1, y1, z0);
                p3 = vector3_make(x1, y1, z1);
            }
            else
                if (dx == -1)
                {
                    p0 = vector3_make(x0, y0, z0);
                    p1 = vector3_make(x0, y0, z1);
                    p2 = vector3_make(x0, y1, z1);
                    p3 = vector3_make(x0, y1, z0);
                }
                else
                {
                    p0 = vector3_make(x0, y0, z0);
                    p1 = vector3_make(x0, y0, z0);
                    p2 = vector3_make(x0, y0, z0);
                    p3 = vector3_make(x0, y0, z0);
                    is_valid = 0;
                }

    if (is_valid)
    {
        is_valid = mesh_add_quad(mesh, p0, p1, p2, p3, FACE_COLOR);
    }

    return is_valid;
}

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

int level_build_mesh(const Level *level, Mesh *mesh)
{
    int x, z, dx, dz, cell, is_valid;

    is_valid = 1;

    for (z = 0; is_valid && z < level->depth; z++)
    {
        for (x = 0; is_valid && x < level->width; x++)
        {
            cell = level_get_cell(level, x, z);

            if (cell == CELL_FLOOR)
            {
                is_valid = level_add_floor(mesh, x, z);
            }
            else
            {
                dx = 0; dz = 1;
                if (is_valid && level_get_cell(level, x + dx, z + dz) == CELL_FLOOR)
                    is_valid = level_add_wall_face(mesh, x, z, dx, dz);

                dx = 0; dz = -1;
                if (is_valid && level_get_cell(level, x + dx, z + dz) == CELL_FLOOR)
                    is_valid = level_add_wall_face(mesh, x, z, dx, dz);

                dx = 1; dz = 0;
                if (is_valid && level_get_cell(level, x + dx, z + dz) == CELL_FLOOR)
                    is_valid = level_add_wall_face(mesh, x, z, dx, dz);

                dx = -1; dz = 0;
                if (is_valid && level_get_cell(level, x + dx, z + dz) == CELL_FLOOR)
                    is_valid = level_add_wall_face(mesh, x, z, dx, dz);
            }
        }
    }

    return is_valid;
}
