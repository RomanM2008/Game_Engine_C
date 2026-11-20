#include "texture.h"

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int texture_init_checker(Texture *texture, int size, int cell, uint32_t color_a, uint32_t color_b)
{
    int is_success, x, y, index;
    size_t pixel_count;

    is_success = 1;

    if (size > 0 && cell > 0)
    {
        pixel_count = (size_t)size * (size_t)size;
        texture->pixels = (uint32_t*)malloc(pixel_count * sizeof(uint32_t));

        if (texture->pixels == NULL)
        {
            printf("Couldn't allocate memory for texture pixels\n");
            is_success = 0;
        }
        else
        {
            texture->w = size;
            texture->h = size;

            for (y = 0; y < size; y++)
            {
                for (x = 0; x < size; x++)
                {
                    index = y * size + x;

                    if ((x / cell + y / cell) % 2 == 0)
                    {
                        texture->pixels[index] = color_a;
                    }
                    else
                    {
                        texture->pixels[index] = color_b;
                    }
                }
            }
        }
    }
    else
    {
        printf("Size and Cell must be greater than 0\n");
        is_success = 0;
    }

    return is_success;
}

void texture_shutdown(Texture *texture)
{
    free(texture->pixels);
    texture->pixels = NULL;
    texture->w = 0;
    texture->h = 0;
}

uint32_t texture_sample(const Texture *texture, float u, float v)
{
    int x, y;
    uint32_t color;

    u = u - floorf(u);
    v = v - floorf(v);

    x = (int)(u * texture->w);
    y = (int)(v * texture->h);

    if (x >= texture->w)
    {
        x = texture->w - 1;
    }

    if (y >= texture->h)
    {
        y = texture->h - 1;
    }

    color = texture->pixels[y * texture->w + x];

    return color;
}
