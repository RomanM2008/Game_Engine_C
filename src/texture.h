#pragma once

#include <stdint.h>

typedef struct Texture
{
    int w;
    int h;
    uint32_t *pixels; // ARGB, row by row
} Texture;

// returns 1 if success. 0 if fail
// size and cell greater than 0
int texture_init_checker(Texture *texture, int size, int cell, uint32_t color_a, uint32_t color_b);

// returns 1 if success. 0 if fail
int texture_init_from_file(Texture *texture, const char *path);

void texture_shutdown(Texture *texture);

// u and v are normalized image coordinates (fractions of the image dimensions)
// (0, 0) is top-left corner
// values outside the [0, 1) range wrap around
// nearest-neighbor filtering is used
uint32_t texture_sample(const Texture *texture, float u, float v);
