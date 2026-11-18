#pragma once
#include "vector.h"

// 4x4 matrix for column vectors: result = M * v
// transforms compose as P * V * M * v (rightmost is applied first)
typedef struct
{
    float m[4][4];
} Matrix4;

// creates identity matrix
Matrix4 matrix4_identity(void);

// multiplies matrix by matrix (a * b)
Matrix4 matrix4_multiply(Matrix4 a, Matrix4 b);

// multiplies matrix by vector (m * v)
Vector4 matrix4_multiply_vector4(Matrix4 m, Vector4 v);

// creates a translate matrix
// Vector3 t is an offset vector
Matrix4 matrix4_translate(Vector3 t);

// creates a scale matrix
// s holds the scale factors along x, y, z
Matrix4 matrix4_scale(Vector3 s);

// returns a rotation around +y axis. Angle in radians
// positive angle is counter-clockwise when looking down from +y
Matrix4 matrix4_rotate_y(float angle);

// returns a rotation around +x axis. Angle in radians
// positive angle is counter-clockwise when looking down from +x
Matrix4 matrix4_rotate_x(float angle);

// returns a perspective projection for a camera looking along -z
// fov_y is the vertical field of view in radians, aspect is width / height
// 0 < near_plane < far_plane
// the depth lies in [-1, 1]: -1 at near_plane, +1 at far_plane
Matrix4 matrix4_perspective(float fov_y, float aspect, float near_plane, float far_plane);

// returns view matrix. world space is translated into camera space
// camera is placed at eye, looks at target (center)
// up gives the approximate upward direction
// the view direction is -z and up direction is +y
// eye != target, target - eye not parallel to up
Matrix4 matrix4_look_at(Vector3 eye, Vector3 target, Vector3 up);
