#include "color.h"
#include "framebuffer.h"

#include <math.h>

Vector3 color_unpack(uint32_t color)
{
    Vector3 color_unpacked;

    color_unpacked.x = (float)((color >> 16) & 0xFF);
    color_unpacked.y = (float)((color >> 8) & 0xFF);
    color_unpacked.z = (float)(color & 0xFF);

    return color_unpacked;
}

uint32_t color_pack(Vector3 color)
{
    uint32_t color_packed;
    uint32_t red, green, blue;

    red = (uint32_t)(fmaxf(0.0f, fminf(color.x, 255.0f)) + 0.5f);
    green = (uint32_t)(fmaxf(0.0f, fminf(color.y, 255.0f)) + 0.5f);
    blue = (uint32_t)(fmaxf(0.0f, fminf(color.z, 255.0f)) + 0.5f);
    color_packed = (red << 16) | (green << 8) | blue | FB_COLOR_ALPHA;

    return color_packed;
}