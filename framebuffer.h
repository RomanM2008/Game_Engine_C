#pragma once

#include <stdint.h>
#include <math.h>

#define FB_CLEAR_COLOR 0xFF000000u // format ARGB
#define FB_CLEAR_DEPTH INFINITY    // lower values are closer to the camera, while higher values are further away
#define FB_COLOR_ALPHA 0xFF000000u

typedef struct
{
    int w, h;
    uint32_t *color;
    float *depth;
} FrameBuffer;

int framebuffer_init(FrameBuffer *fb, int w, int h);

void framebuffer_clear(FrameBuffer *fb, uint32_t clear_color, float clear_depth);

void framebuffer_shutdown(FrameBuffer *fb);
