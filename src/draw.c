#include "draw.h"

#include "framebuffer.h"

void draw_test_gradient(FrameBuffer *fb)
{
    int x, y;

    for (y = 0; y < fb->h; y++)
    {
        for (x = 0; x < fb->w; x++)
        {
            fb->color[y * fb->w + x] = FB_COLOR_ALPHA
                | ((uint32_t)(x * 255 / fb->w) << 16)
                | ((uint32_t)(y * 255 / fb->h) << 8);
        }
    }
}

void draw_scene(FrameBuffer *fb)
{
    framebuffer_clear(fb, FB_CLEAR_COLOR, FB_CLEAR_DEPTH);
    draw_test_gradient(fb);
}

