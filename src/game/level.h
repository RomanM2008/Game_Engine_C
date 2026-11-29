#pragma once

#include <stdint.h>

#define CELL_FLOOR 0
#define CELL_BRICK 1
#define CELL_METAL 2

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
