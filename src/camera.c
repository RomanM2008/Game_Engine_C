#include "camera.h"

#include <math.h>

#define WORLD_UP_X 0.0f
#define WORLD_UP_Y 1.0f
#define WORLD_UP_Z 0.0f
#define PITCH_LIMIT 1.5533f

static Vector3 camera_forward(const Camera *camera)
{
    Vector3 forward;
    float cos_pitch;

    cos_pitch = cosf(camera->pitch);
    forward = vector3_make(-sinf(camera->yaw) * cos_pitch,
                           sinf(camera->pitch),
                           -cosf(camera->yaw) * cos_pitch);

    return forward;
}

Camera camera_make(Vector3 position, float yaw, float pitch)
{
    Camera camera;

    camera.position = position;
    camera.yaw = yaw;
    camera.pitch = pitch;

    return camera;
}

Matrix4 camera_view(const Camera *camera)
{
    Vector3 forward, target, up;
    Matrix4 view;

    forward = camera_forward(camera);
    target = vector3_add(camera->position, forward);
    up = vector3_make(WORLD_UP_X, WORLD_UP_Y, WORLD_UP_Z);
    view = matrix4_look_at(camera->position, target, up);

    return view;
}

void camera_look(Camera *camera, float delta_yaw, float delta_pitch)
{
    camera->yaw += delta_yaw;
    camera->pitch += delta_pitch;

    camera->pitch = fminf(camera->pitch, PITCH_LIMIT);
    camera->pitch = fmaxf(camera->pitch, -PITCH_LIMIT);
}

void camera_move(Camera *camera, float forward_amount, float right_amount)
{
    Vector3 forward, right, step;

    forward = vector3_make(-sinf(camera->yaw), 0.0f, -cosf(camera->yaw));
    right = vector3_make(cosf(camera->yaw), 0.0f, -sinf(camera->yaw));
    step = vector3_add(vector3_scale(forward, forward_amount), vector3_scale(right, right_amount));

    camera->position = vector3_add(camera->position, step);
}
