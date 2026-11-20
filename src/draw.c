#include "draw.h"

#include "framebuffer.h"
#include "mesh.h"
#include "raster.h"
#include "texture.h"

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

static Vector4 draw_transform_vertex(Matrix4 mvp, Vector3 position)
{
    Vector4 position_w;
    Vector4 transformed_position;

    position_w = vector4_make(position.x, position.y, position.z, 1.0f);

    transformed_position = matrix4_multiply_vector4(mvp, position_w);

    return transformed_position;
}

static int draw_is_in_front(Vector4 clip)
{
    int is_in_front;

    is_in_front = 0;

    if (clip.w > 0 && clip.z >= -clip.w)
    {
        is_in_front = 1;
    }

    return is_in_front;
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
    Vector3 eye, target, up;
    float aspect;

    eye = vector3_make(CAMERA_X, CAMERA_Y, CAMERA_Z);
    target = vector3_make(TARGET_X, TARGET_Y, TARGET_Z);
    up = vector3_make(UP_X, UP_Y, UP_Z);

    framebuffer_clear(fb, FB_CLEAR_COLOR, FB_CLEAR_DEPTH);
    aspect = (float)fb->w / (float)fb->h;

    spin = matrix4_rotate_y(angle);
    rock = matrix4_rotate_x(tilt);
    model = matrix4_multiply(rock, spin);
    view = matrix4_look_at(eye, target, up);
    projection = matrix4_perspective(FOV_Y, aspect, NEAR_PLANE, FAR_PLANE);

    draw_mesh(fb, mesh, texture, model, view, projection);
}

void draw_mesh(FrameBuffer *fb, const Mesh *mesh, const Texture *texture, Matrix4 model,
               Matrix4 view, Matrix4 projection)
{
    Matrix4 mvp;
    Vector4 clip0, clip1, clip2;
    RasterVertex v0, v1, v2;
    MeshTriangle triangle;
    int i, is_visible;
    float area;

    mvp = matrix4_multiply(projection, matrix4_multiply(view, model));

    for (i = 0; i < mesh->triangle_count; i++)
    {
        triangle = mesh->triangles[i];

        clip0 = draw_transform_vertex(mvp, mesh->vertices[triangle.a].position);
        clip1 = draw_transform_vertex(mvp, mesh->vertices[triangle.b].position);
        clip2 = draw_transform_vertex(mvp, mesh->vertices[triangle.c].position);

        is_visible = draw_is_in_front(clip0) && draw_is_in_front(clip1) &&
                     draw_is_in_front(clip2);

        if (is_visible)
        {
            v0 = raster_vertex_from_clip(clip0, fb->w, fb->h, triangle.color, mesh->vertices[triangle.a].uv);
            v1 = raster_vertex_from_clip(clip1, fb->w, fb->h, triangle.color, mesh->vertices[triangle.b].uv);
            v2 = raster_vertex_from_clip(clip2, fb->w, fb->h, triangle.color, mesh->vertices[triangle.c].uv);

            area = raster_triangle_area(v0.position, v1.position, v2.position);

            if (draw_is_front_facing(area))
            {
                raster_draw_triangle(fb, texture, v0, v1, v2);
            }
        }
    }
}
