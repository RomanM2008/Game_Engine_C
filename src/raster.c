#include "raster.h"
#include "framebuffer.h"
#include "color.h"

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

RasterVertex raster_vertex_make(Vector2 position, float z, float inv_w, uint32_t color)
{
    RasterVertex vertex;

    vertex.position = position;
    vertex.z = z;
    vertex.inv_w = inv_w;
    vertex.color = color;

    return vertex;
}

RasterVertex raster_vertex_from_clip(Vector4 clip, int width, int height, uint32_t color)
{
    RasterVertex vertex;
    Vector2 position;
    float inv_w;
    float ndc_x, ndc_y, ndc_z;
    float screen_x, screen_y;

    inv_w = 1.0f / clip.w;

    ndc_x = clip.x * inv_w;
    ndc_y = clip.y * inv_w;
    ndc_z = clip.z * inv_w;

    screen_x = (ndc_x + 1.0f) * 0.5f * (float)width;
    screen_y = (1.0f - ndc_y) * 0.5f * (float)height;

    position = vector2_make(screen_x, screen_y);
    vertex = raster_vertex_make(position, ndc_z, inv_w, color);

    return vertex;
}

void raster_draw_triangle(FrameBuffer *fb, RasterVertex v0, RasterVertex v1, RasterVertex v2)
{
    Vector2 p;
    Vector3 c0, c1, c2;
    Vector3 c0_scaled, c1_scaled, c2_scaled;
    Vector3 interpolated_color;
    uint32_t interpolated_color_packed;
    float area, w0, w1, w2;
    float raw_max_x, raw_max_y, raw_min_x, raw_min_y;
    float area_inv, z;
    int max_x, max_y, min_x, min_y;
    int x, y;

    area = raster_edge(v0.position, v1.position, v2.position);

    if (fabsf(area) > MIN_TRIANGLE_AREA)
    {
        area_inv = 1.0f / area;

        c0 = color_unpack(v0.color);
        c1 = color_unpack(v1.color);
        c2 = color_unpack(v2.color);

        raw_min_x = floorf(fminf(v0.position.x, fminf(v1.position.x, v2.position.x)));
        raw_max_x = ceilf(fmaxf(v0.position.x, fmaxf(v1.position.x, v2.position.x)));
        raw_min_y = floorf(fminf(v0.position.y, fminf(v1.position.y, v2.position.y)));
        raw_max_y = ceilf(fmaxf(v0.position.y, fmaxf(v1.position.y, v2.position.y)));

        min_x = (int)fmaxf(0.0f, fminf(raw_min_x, (float)fb->w));
        max_x = (int)fmaxf(-1.0f, fminf(raw_max_x, (float)(fb->w - 1)));
        min_y = (int)fmaxf(0.0f, fminf(raw_min_y, (float)fb->h));
        max_y = (int)fmaxf(-1.0f, fminf(raw_max_y, (float)(fb->h - 1)));

        for (y = min_y; y <= max_y; y++)
        {
            for (x = min_x; x <= max_x; x++)
            {
                p = vector2_make((float)x + 0.5f, (float)y + 0.5f);

                w0 = raster_edge(v1.position, v2.position, p) * area_inv;
                w1 = raster_edge(v2.position, v0.position, p) * area_inv;
                w2 = raster_edge(v0.position, v1.position, p) * area_inv;

                if (w0 >= 0.0f && w1 >= 0.0f && w2 >= 0.0f)
                {
                    z = w0 * v0.z + w1 * v1.z + w2 * v2.z;

                    if (framebuffer_depth_test_set(fb, x, y, z))
                    {
                        c0_scaled = vector3_scale(c0, w0);
                        c1_scaled = vector3_scale(c1, w1);
                        c2_scaled = vector3_scale(c2, w2);

                        interpolated_color = vector3_add(
                            c0_scaled,
                            vector3_add(c1_scaled, c2_scaled));
                        interpolated_color_packed = color_pack(interpolated_color);

                        framebuffer_put_pixel(fb, x, y, interpolated_color_packed);
                    }
                }
            }
        }
    }
}

void raster_fill_triangle(FrameBuffer *fb, Vector2 v0, Vector2 v1, Vector2 v2, uint32_t color)
{
    raster_fill_triangle_gradient(fb, v0, v1, v2, color, color, color);
}

void raster_fill_triangle_gradient(FrameBuffer *fb, Vector2 v0, Vector2 v1, Vector2 v2,
                                   uint32_t color0, uint32_t color1, uint32_t color2)
{
    Vector2 p;
    Vector3 c0, c1, c2;
    Vector3 c0_scaled, c1_scaled, c2_scaled;
    Vector3 interpolated_color;
    uint32_t interpolated_color_packed;
    float area, w0, w1, w2;
    float raw_max_x, raw_max_y, raw_min_x, raw_min_y;
    float area_inv;
    int max_x, max_y, min_x, min_y;
    int x, y;

    area = raster_edge(v0, v1, v2);

    if (fabsf(area) > MIN_TRIANGLE_AREA)
    {
        area_inv = 1.0f / area;

        c0 = color_unpack(color0);
        c1 = color_unpack(color1);
        c2 = color_unpack(color2);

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

                w0 = raster_edge(v1, v2, p) * area_inv;
                w1 = raster_edge(v2, v0, p) * area_inv;
                w2 = raster_edge(v0, v1, p) * area_inv;

                if (w0 >= 0.0f && w1 >= 0.0f && w2 >= 0.0f)
                {
                    c0_scaled = vector3_scale(c0, w0);
                    c1_scaled = vector3_scale(c1, w1);
                    c2_scaled = vector3_scale(c2, w2);

                    interpolated_color = vector3_add(
                        c0_scaled,
                        vector3_add(c1_scaled, c2_scaled));
                    interpolated_color_packed = color_pack(interpolated_color);

                    framebuffer_put_pixel(fb, x, y, interpolated_color_packed);
                }
            }
        }
    }
}
