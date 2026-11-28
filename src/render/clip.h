#pragma once

#include "../core/vector.h"

typedef struct
{
    Vector4 position;
    Vector2 uv;
} ClipVertex;

ClipVertex clip_vertex_make(Vector4 position, Vector2 uv);

// returns a when t=0 and b when t=1
ClipVertex clip_vertex_lerp(ClipVertex a, ClipVertex b, float t);

int clip_triangle_near(const ClipVertex in[3], ClipVertex out[4]);
