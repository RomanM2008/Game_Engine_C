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
