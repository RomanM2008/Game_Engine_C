#include "fog.h"

#include "math.h"

static float fog_visibility(const Fog *fog, float w)
{
    float range, visibility;

    range = fog->end - fog->start;
    visibility = (fog->end - w) / range;

    visibility = fmaxf(0.0f, fminf(1.0f, visibility));

    return visibility;
}

Vector3 fog_apply(const Fog *fog, Vector3 color, float w)
{
    Vector3 applied;
    float visibility;

    visibility = fog_visibility(fog, w);
    applied = vector3_lerp(fog->color, color, visibility);

    return applied;
}

Fog fog_make(Vector3 color, float start, float end)
{
    Fog fog;

    fog.color = color;
    fog.start = start;
    fog.end = end;

    return fog;
}
