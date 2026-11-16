#include "framebuffer.h"

#include <stdlib.h>
#include <stdio.h>

int framebuffer_init(FrameBuffer *fb, int w, int h)
{
    int is_valid;

    is_valid = 1;

    fb->w = w;
    fb->h = h;
    fb->color = malloc((size_t)w * h * sizeof(uint32_t));
    if (!fb->color)
    {
        printf("Could not allocate framebuffer memory for color!\n");
        is_valid = 0;
    }
    if (is_valid)
    {
        fb->depth = malloc((size_t)w * h * sizeof(float));
        if (!fb->depth)
        {
            printf("Could not allocate framebuffer memory for depth!\n");
            is_valid = 0;
        }
    }

    return is_valid;
}

void framebuffer_clear(FrameBuffer *fb, uint32_t clear_color, float clear_depth)
{
    int size, i;

    size = fb->w * fb->h;

    for (i = 0; i < size; i++)
    {
        fb->color[i] = clear_color;
    }

    for (i = 0; i < size; i++)
    {
        fb->depth[i] = clear_depth;
    }
}

void framebuffer_shutdown(FrameBuffer *fb)
{
    free(fb->color);
    free(fb->depth);
    fb->color = NULL;
    fb->depth = NULL;
    fb->w = 0;
    fb->h = 0;
}

void framebuffer_put_pixel(FrameBuffer *fb, int x, int y, uint32_t color)
{
    if (x > -1 && x < fb->w && y > -1 && y < fb->h)
    {
        fb->color[y * fb->w + x] = color;
    }
}

int framebuffer_depth_test_set(FrameBuffer *fb, int x, int y, float z)
{
    int is_valid;
    int index;

    is_valid = 0;

    if (x > -1 && x < fb->w && y > -1 && y < fb->h)
    {
        index = y * fb->w + x;

        if (z < fb->depth[index])
        {
            fb->depth[index] = z;
            is_valid = 1;
        }
    }

    return is_valid;
}
