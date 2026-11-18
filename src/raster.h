#pragma once

#include "vector.h"

#include <stdint.h>

struct FrameBuffer;

typedef struct
{
    Vector2 position;     // position in px, O(0, 0) is left right corner, y goes down
    float z;              // depth in NDC, less is closer
    float inv_w;          // 1/w
    uint32_t color;       // ARGB
} RasterVertex;

RasterVertex raster_vertex_make(Vector2 position, float z, float inv_w, uint32_t color);

// clip coords, w > 0, there is no checks, inv_w that is 1/w
// x and y can be out of the screen they are just ignored
// returns in pixels, (0, 0) is top left, y goes down
// z in result is NDC and less is closer
// width and height are in px, color doesn't changed
RasterVertex raster_vertex_from_clip(Vector4 clip, int width, int height, uint32_t color);

void raster_draw_triangle(struct FrameBuffer *fb, RasterVertex v0, RasterVertex v1, RasterVertex v2);

void raster_fill_triangle(struct FrameBuffer *fb, Vector2 v0, Vector2 v1, Vector2 v2, uint32_t color);

// color_i refers to the color of v_i
// colors are in ARGB
void raster_fill_triangle_gradient(struct FrameBuffer *fb, Vector2 v0, Vector2 v1, Vector2 v2,
                                   uint32_t color0, uint32_t color1, uint32_t color2);

// returns twice the signed area of triangle (a, b, p). Positive when p
// is on the left of ab in a y-up system, zero when p lies on the line
float raster_triangle_area(Vector2 a, Vector2 b, Vector2 c);
