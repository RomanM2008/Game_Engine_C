#pragma once

#include "../core/vector.h"

typedef struct Light
{
    Vector3 direction;
    float ambient;
} Light;

// normalizes direction, but not 0
// ambient [0, 1]
Light light_make(Vector3 direction, float ambient);

// brightness will be [ambient, 1]
// normal must be unit
float light_brightness(const Light *light, Vector3 normal);
