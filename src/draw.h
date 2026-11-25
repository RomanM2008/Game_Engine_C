#pragma once

#include "matrix4.h"

struct FrameBuffer;
struct Texture;
struct Mesh;
struct Fog;
struct Light;
struct Camera;

void draw_test_gradient(struct FrameBuffer *fb);

void draw_scene(struct FrameBuffer *fb, const struct Mesh *mesh,
                const struct Texture *texture, const struct Camera *camera,
                float angle, float tilt);

// triangles crossing the near plane are clipped, triangles fully behind it are skipped
// the front face is counted ccw, the back one just cw
// only front face is rendered
// the color is taken from a triangle
// texture is not NULL and initialized
void draw_mesh(struct FrameBuffer *fb, const struct Mesh *mesh, const struct Texture *texture,
               const struct Fog *fog, const struct Light *light,
               Matrix4 model, Matrix4 view, Matrix4 projection);
