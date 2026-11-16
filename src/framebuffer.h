#pragma once

#include <stdint.h>
#include <math.h>

#define FB_CLEAR_COLOR 0xFF000000u // format ARGB
#define FB_CLEAR_DEPTH INFINITY    // lower values are closer to the camera, while higher values are further away
#define FB_COLOR_ALPHA 0xFF000000u

typedef struct FrameBuffer
{
    int w, h;
    uint32_t *color;
    float *depth;
} FrameBuffer;

int framebuffer_init(FrameBuffer *fb, int w, int h);

void framebuffer_clear(FrameBuffer *fb, uint32_t clear_color, float clear_depth);

void framebuffer_shutdown(FrameBuffer *fb);

// -1 < x < w and -1 < y < h pixels outside the frame are ignored
// (0; 0) locates in the left top corner, so y axis is pointed down and x is pointed right
// color should be in ARGB format
void framebuffer_put_pixel(FrameBuffer *fb, int x, int y, uint32_t color);

// pixel passes the test only if z < depth and if 1 framebuffers depth is rewritten with z
// if the pixel is out of the screen then the function returns 0 and ignores it
// 1 means that the pixel must be drawn

// 1 means that pixel must be drawn, 0 mustn't, the function doesn't work with color
// if the pixel is out of the screen, the function returns 0
// if 1, framebuffer's depth is rewritten with z
int framebuffer_depth_test_set(FrameBuffer *fb, int x, int y, float z);
