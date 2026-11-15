#include "raster.h"
#include "framebuffer.h"

#include <math.h>

#define MIN_TRIANGLE_AREA 1e-6f

// returns twice the signed area of triangle (a, b, p). Positive when p
// is on the left of ab in a y-up system, zero when p lies on the line
static float raster_edge(Vector2 a, Vector2 b, Vector2 p)
{
    float edge_value;

    edge_value = (b.x - a.x) * (p.y - a.y) - (b.y - a.y) * (p.x - a.x);

    return edge_value;
}

void raster_fill_triangle(FrameBuffer *fb, Vector2 v0, Vector2 v1, Vector2 v2, uint32_t color)
{
    Vector2 p;
    float area, w0, w1, w2;
    float raw_max_x, raw_max_y, raw_min_x, raw_min_y;
    int max_x, max_y, min_x, min_y;
    int x, y;

    area = raster_edge(v0, v1, v2);

    if (fabsf(area) > MIN_TRIANGLE_AREA)
    {
        raw_min_x = floorf(fminf(v0.x, fminf(v1.x, v2.x)));
        raw_max_x = ceilf(fmaxf(v0.x, fmaxf(v1.x, v2.x)));
        raw_min_y = floorf(fminf(v0.y, fminf(v1.y, v2.y)));
        raw_max_y = ceilf(fmaxf(v0.y, fmaxf(v1.y, v2.y)));

        min_x = (int)fmaxf(0.0f, fminf(raw_min_x, (float)fb->w));
        max_x = (int)fmaxf(-1.0f, fminf(raw_max_x, (float)(fb->w - 1)));
        min_y = (int)fmaxf(0.0f, fminf(raw_min_y, (float)fb->h));
        max_y = (int)fmaxf(-1.0f, fminf(raw_max_y, (float)(fb->h - 1)));

        for (y = min_y; y <= max_y; y++)
        {
            for (x = min_x; x <= max_x; x++)
            {
                p = vector2_make((float)x + 0.5f, (float)y + 0.5f);

                w0 = raster_edge(v1, v2, p) / area;
                w1 = raster_edge(v2, v0, p) / area;
                w2 = raster_edge(v0, v1, p) / area;

                if (w0 >= 0.0f && w1 >= 0.0f && w2 >= 0.0f)
                {
                    framebuffer_put_pixel(fb, x, y, color);
                }
            }
        }
    }
}
