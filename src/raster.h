#pragma once

#include "vector.h"
#include "framebuffer.h"

#include <stdint.h>

void raster_fill_triangle(FrameBuffer *fb, Vector2 v0, Vector2 v1, Vector2 v2, uint32_t color);

// color_i refers to the color of v_i
// colors are in ARGB
void raster_fill_triangle_gradient(FrameBuffer *fb, Vector2 v0, Vector2 v1, Vector2 v2,
                                   uint32_t color0, uint32_t color1, uint32_t color2);
