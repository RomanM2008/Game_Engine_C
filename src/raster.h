#pragma once

#include "vector.h"
#include "framebuffer.h"

#include <stdint.h>

void raster_fill_triangle(FrameBuffer *fb, Vector2 v0, Vector2 v1, Vector2 v2, uint32_t color);