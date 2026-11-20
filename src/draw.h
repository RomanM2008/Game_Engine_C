#pragma once

#include "matrix4.h"

struct FrameBuffer;
struct Texture;
struct Mesh;

void draw_test_gradient(struct FrameBuffer *fb);

void draw_scene(struct FrameBuffer *fb, const struct Mesh *mesh,
                const struct Texture *texture, float angle, float tilt);

// if one of the vertices is located behind the near plane then the whole triangle is skipped
// the front face is counted ccw, the back one just cw
// only front face is rendered
// the color is taken from from a triangle
// texture is not NULL and initialized
void draw_mesh(struct FrameBuffer *fb, const struct Mesh *mesh, const struct Texture *texture,
               Matrix4 model, Matrix4 view, Matrix4 projection);
