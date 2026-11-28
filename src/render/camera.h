#pragma once

#include "../core/vector.h"
#include "../core/matrix4.h"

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

// angles in radians, positive delta_yaw turns left, positive delta_pitch looks up
// pitch [-89, 89]
void camera_look(Camera *camera, float delta_yaw, float delta_pitch);

// distance in world coords
void camera_move(Camera *camera, float forward_amount, float right_amount);
