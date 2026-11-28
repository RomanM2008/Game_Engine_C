#include "raster.h"

#include "../core/color.h"
#include "../core/framebuffer.h"
#include "texture.h"
#include "fog.h"

#include <math.h>

#define MIN_TRIANGLE_AREA 1e-6f

float raster_triangle_area(Vector2 a, Vector2 b, Vector2 p)
{
    float edge_value;

    edge_value = (b.x - a.x) * (p.y - a.y) - (b.y - a.y) * (p.x - a.x);

    return edge_value;
}

RasterVertex raster_vertex_make(Vector2 position, Vector2 uv, float z, float inv_w, uint32_t color)
{
    RasterVertex vertex;

    vertex.position = position;
    vertex.uv = uv;
    vertex.z = z;
    vertex.inv_w = inv_w;
    vertex.color = color;

    return vertex;
}

RasterVertex raster_vertex_from_clip(Vector4 clip, int width, int height, uint32_t color, Vector2 uv)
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
    vertex = raster_vertex_make(position, uv, ndc_z, inv_w, color);

    return vertex;
}

void raster_draw_triangle(FrameBuffer *fb, const Texture *texture, const Fog *fog,
                          float brightness, RasterVertex v0, RasterVertex v1, RasterVertex v2)
{
    Vector3 uv_over_w0, uv_over_w1, uv_over_w2;
    Vector3 interpolated;
    Vector3 rgb;
    Vector2 p;
    float area, w0, w1, w2;
    float raw_max_x, raw_max_y, raw_min_x, raw_min_y;
    float area_inv, z;
    float u, v, pixel_w;
    uint32_t texel_color, final_color;
    int max_x, max_y, min_x, min_y;
    int x, y;

    area = raster_triangle_area(v0.position, v1.position, v2.position);

    if (fabsf(area) > MIN_TRIANGLE_AREA)
    {
        area_inv = 1.0f / area;

        raw_min_x = floorf(fminf(v0.position.x, fminf(v1.position.x, v2.position.x)));
        raw_max_x = ceilf(fmaxf(v0.position.x, fmaxf(v1.position.x, v2.position.x)));
        raw_min_y = floorf(fminf(v0.position.y, fminf(v1.position.y, v2.position.y)));
        raw_max_y = ceilf(fmaxf(v0.position.y, fmaxf(v1.position.y, v2.position.y)));

        min_x = (int)fmaxf(0.0f, fminf(raw_min_x, (float)fb->w));
        max_x = (int)fmaxf(-1.0f, fminf(raw_max_x, (float)(fb->w - 1)));
        min_y = (int)fmaxf(0.0f, fminf(raw_min_y, (float)fb->h));
        max_y = (int)fmaxf(-1.0f, fminf(raw_max_y, (float)(fb->h - 1)));

        uv_over_w0 = vector3_make(v0.uv.x * v0.inv_w, v0.uv.y * v0.inv_w, v0.inv_w);
        uv_over_w1 = vector3_make(v1.uv.x * v1.inv_w, v1.uv.y * v1.inv_w, v1.inv_w);
        uv_over_w2 = vector3_make(v2.uv.x * v2.inv_w, v2.uv.y * v2.inv_w, v2.inv_w);

        for (y = min_y; y <= max_y; y++)
        {
            for (x = min_x; x <= max_x; x++)
            {
                p = vector2_make((float)x + 0.5f, (float)y + 0.5f);

                w0 = raster_triangle_area(v1.position, v2.position, p) * area_inv;
                w1 = raster_triangle_area(v2.position, v0.position, p) * area_inv;
                w2 = raster_triangle_area(v0.position, v1.position, p) * area_inv;

                if (w0 >= 0.0f && w1 >= 0.0f && w2 >= 0.0f)
                {
                    z = w0 * v0.z + w1 * v1.z + w2 * v2.z;

                    if (framebuffer_depth_test_set(fb, x, y, z))
                    {
                        interpolated = vector3_add(vector3_scale(uv_over_w0, w0),
                                                   vector3_add(vector3_scale(uv_over_w1, w1),
                                                                  vector3_scale(uv_over_w2, w2)));

                        pixel_w = 1.0f / interpolated.z;

                        u = interpolated.x * pixel_w;
                        v = interpolated.y * pixel_w;
                        texel_color = texture_sample(texture, u, v);
                        rgb = color_unpack(texel_color);
                        rgb = vector3_scale(rgb, brightness);
                        rgb = fog_apply(fog, rgb, pixel_w);
                        final_color = color_pack(rgb);
                        framebuffer_put_pixel(fb, x, y, final_color);
                    }
                }
            }
        }
    }
}
