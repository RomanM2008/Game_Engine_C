#pragma once

#include <stdint.h>

#define CELL_FLOOR 0
#define CELL_BRICK 1
#define CELL_METAL 2

struct Mesh;

typedef struct Level
{
    int width;
    int depth;
    uint8_t *cells; // index of cell z * width + x
} Level;

// use memset before init
// all cells are CELL_FLOOR
// width, depth > 0
// 1 if success and 0 if fail
int level_init(Level *level, int width, int depth);

// works on partly created object
void level_shutdown(Level *level);

// if index is out of range returns CELL_BRICK
int level_get_cell(const Level *level, int x, int z);

void level_set_cell(Level *level, int x, int z, int cell);

// x and z are world coords. cell (i, j) takes place [i, i+1) in x and [j, j+1) in z
// returns 1 if all cells touched by the square are CELL_FLOOR
// radius must be [0, 0.5)
int level_is_walkable(const Level *level, float x, float z, float radius);

// mesh is already initialized
// returns 1 if success, 0 if fail
int level_build_mesh(const Level *level, struct Mesh *mesh);
