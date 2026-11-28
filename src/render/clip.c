#include "clip.h"

static float clip_near_distance(ClipVertex v)
{
    float distance;

    distance = v.position.z + v.position.w;

    return distance;
}

ClipVertex clip_vertex_make(Vector4 position, Vector2 uv)
{
    ClipVertex clip_vertex;

    clip_vertex.position = position;
    clip_vertex.uv = uv;

    return clip_vertex;
}

ClipVertex clip_vertex_lerp(ClipVertex a, ClipVertex b, float t)
{
    ClipVertex vertex_lerp;

    vertex_lerp = clip_vertex_make(
        vector4_lerp(a.position, b.position, t),
        vector2_lerp(a.uv, b.uv, t));

    return vertex_lerp;
}

int clip_triangle_near(const ClipVertex in[3], ClipVertex out[4])
{
    ClipVertex current, following;
    int i, next, count;
    float distance_current, distance_next, t;
    int is_current_inside, is_next_inside;

    count = 0;

    for (i = 0; i < 3; i++)
    {
        next = (i + 1) % 3;
        current = in[i];
        following = in[next];

        distance_current = clip_near_distance(current);
        distance_next = clip_near_distance(following);

        is_current_inside = (distance_current >= 0);
        is_next_inside = (distance_next >= 0);

        if (is_current_inside)
        {
            out[count] = current;
            count++;
        }

        if (is_current_inside != is_next_inside)
        {
            t = distance_current / (distance_current - distance_next);
            out[count] = clip_vertex_lerp(current, following, t);
            count++;
        }
    }

    return count;
}
