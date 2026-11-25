#include "draw.h"

#include "color.h"
#include "framebuffer.h"
#include "mesh.h"
#include "raster.h"
#include "texture.h"
#include "clip.h"
#include "fog.h"
#include "light.h"

#define FOV_Y 1.0472f // 60 degrees in radians
#define NEAR_PLANE 0.1f
#define FAR_PLANE 100.0f
#define CAMERA_X 0.0f
#define CAMERA_Y 1.5f
#define CAMERA_Z 4.0f
#define TARGET_X 0.0f
#define TARGET_Y 0.0f
#define TARGET_Z 0.0f
#define UP_X 0.0f
#define UP_Y 1.0f
#define UP_Z 0.0f
#define FOG_START 100.0f
#define FOG_END 200.0f
#define LIGHT_DIR_X 0.4f
#define LIGHT_DIR_Y 1.0f
#define LIGHT_DIR_Z 0.6f
#define LIGHT_AMBIENT 0.3f

static Vector4 draw_transform_vertex(Matrix4 mvp, Vector3 position)
{
    Vector4 position_w;
    Vector4 transformed_position;

    position_w = vector4_make(position.x, position.y, position.z, 1.0f);

    transformed_position = matrix4_multiply_vector4(mvp, position_w);

    return transformed_position;
}

// returns 1 if area < 0 (CCW in NDC and y is inverted)
static int draw_is_front_facing(float area)
{
    int is_in_front;

    is_in_front = 0;

    if (area < 0)
    {
        is_in_front = 1;
    }

    return is_in_front;
}

static ClipVertex draw_make_clip_vertex(Matrix4 mvp, MeshVertex mesh_vertex)
{
    ClipVertex clip;

    clip = clip_vertex_make(draw_transform_vertex(mvp, mesh_vertex.position), mesh_vertex.uv);

    return clip;
}

static void draw_emit_triangle(FrameBuffer *fb, const Texture *texture, const Fog *fog,
                               float brightness, ClipVertex a, ClipVertex b, ClipVertex c,
                               uint32_t color)
{
    RasterVertex v0, v1, v2;
    float area;

    v0 = raster_vertex_from_clip(a.position, fb->w, fb->h, color, a.uv);
    v1 = raster_vertex_from_clip(b.position, fb->w, fb->h, color, b.uv);
    v2 = raster_vertex_from_clip(c.position, fb->w, fb->h, color, c.uv);

    area = raster_triangle_area(v0.position, v1.position, v2.position);

    if (draw_is_front_facing(area))
    {
        raster_draw_triangle(fb, texture, fog, brightness, v0, v1, v2);
    }
}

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

void draw_scene(FrameBuffer *fb, const Mesh *mesh, const Texture *texture, float angle, float tilt)
{
    Matrix4 model, view, projection, spin, rock;
    Vector3 eye, target, up, fog_color, light_direction;
    Fog fog;
    Light light;
    float aspect;

    eye = vector3_make(CAMERA_X, CAMERA_Y, CAMERA_Z);
    target = vector3_make(TARGET_X, TARGET_Y, TARGET_Z);
    up = vector3_make(UP_X, UP_Y, UP_Z);

    fog_color = color_unpack(FB_CLEAR_COLOR);
    fog = fog_make(fog_color, FOG_START, FOG_END);

    light_direction = vector3_make(LIGHT_DIR_X, LIGHT_DIR_Y, LIGHT_DIR_Z);
    light = light_make(light_direction, LIGHT_AMBIENT);

    framebuffer_clear(fb, FB_CLEAR_COLOR, FB_CLEAR_DEPTH);
    aspect = (float)fb->w / (float)fb->h;

    spin = matrix4_rotate_y(angle);
    rock = matrix4_rotate_x(tilt);
    model = matrix4_multiply(rock, spin);
    view = matrix4_look_at(eye, target, up);
    projection = matrix4_perspective(FOV_Y, aspect, NEAR_PLANE, FAR_PLANE);

    draw_mesh(fb, mesh, texture, &fog, &light, model, view, projection);
}

void draw_mesh(FrameBuffer *fb, const Mesh *mesh, const Texture *texture, const Fog *fog,
               const Light *light, Matrix4 model, Matrix4 view, Matrix4 projection)
{
    Matrix4 mvp;
    ClipVertex corners[3];
    ClipVertex clipped[4];
    MeshTriangle triangle;
    Vector3 p0, p1, p2, edge1, edge2, normal;
    Vector4 normal_w;
    float brightness;
    int i, j, count, count_reduced;

    mvp = matrix4_multiply(projection, matrix4_multiply(view, model));

    for (i = 0; i < mesh->triangle_count; i++)
    {
        triangle = mesh->triangles[i];

        p0 = mesh->vertices[triangle.a].position;
        p1 = mesh->vertices[triangle.b].position;
        p2 = mesh->vertices[triangle.c].position;

        edge1 = vector3_sub(p1, p0);
        edge2 = vector3_sub(p2, p0);
        normal = vector3_cross(edge1, edge2);
        normal_w = vector4_make(normal.x, normal.y, normal.z, 0.0f);
        normal_w = matrix4_multiply_vector4(model, normal_w);
        normal = vector3_make(normal_w.x, normal_w.y, normal_w.z);
        normal = vector3_normalize(normal);

        brightness = light_brightness(light, normal);

        corners[0] = draw_make_clip_vertex(mvp, mesh->vertices[triangle.a]);
        corners[1] = draw_make_clip_vertex(mvp, mesh->vertices[triangle.b]);
        corners[2] = draw_make_clip_vertex(mvp, mesh->vertices[triangle.c]);

        count = clip_triangle_near(corners, clipped);
        count_reduced = count - 1;

        for (j = 1; j < count_reduced; j++)
        {
            draw_emit_triangle(fb, texture, fog, brightness, clipped[0], clipped[j],
                               clipped[j + 1], triangle.color);
        }
    }
}
