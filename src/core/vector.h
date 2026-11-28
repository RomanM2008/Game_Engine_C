#pragma once

typedef struct
{
    float x;
    float y;
} Vector2;

typedef struct
{
    float x;
    float y;
    float z;
} Vector3;

typedef struct
{
    float x;
    float y;
    float z;
    float w;
} Vector4;

Vector2 vector2_make(float x, float y);

Vector2 vector2_lerp(Vector2 a, Vector2 b, float t);

Vector4 vector4_make(float x, float y, float z, float w);

Vector4 vector4_lerp(Vector4 a, Vector4 b, float t);

Vector3 vector3_make(float x, float y, float z);

Vector3 vector3_add(Vector3 a, Vector3 b);

Vector3 vector3_sub(Vector3 a, Vector3 b);

Vector3 vector3_scale(Vector3 v, float c);

float vector3_dot(Vector3 a, Vector3 b);

Vector3 vector3_cross(Vector3 a, Vector3 b);

float vector3_length(Vector3 v);

// returns zero vector if length of v is less than epsilon
Vector3 vector3_normalize(Vector3 v);

// a + t * (b - a)
// t = 0 -> a, t = 1 -> b
Vector3 vector3_lerp(Vector3 a, Vector3 b, float t);
