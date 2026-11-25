#pragma once

#include "vector.h"
#include "matrix4.h"

typedef struct Camera
{
    Vector3 position;
    float yaw;
    float pitch;
} Camera;

// radians, yaw = 0 looks along -z
// positive yaw turns left
// positive pitch looks up
Camera camera_make(Vector3 position, float yaw, float pitch);

// camera is not NULL
// returns Matrix view
// pitch must be (-90.0, 90.0)
Matrix4 camera_view(const Camera *camera);
