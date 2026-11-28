#pragma once

#include "../core/vector.h"

typedef struct Fog
{
    Vector3 color; // RGB, 0..255
    float start;
    float end;
} Fog;

Fog fog_make(Vector3 color, float start, float end);

// start < end, w <= start there is no fog, w >= end the color is fully fog, w > 0, color 0..255
Vector3 fog_apply(const Fog *fog, Vector3 color, float w);