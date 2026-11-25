#include "vector.h"

#include <math.h>

#define EPSILON 1e-6f // if the len of vector is less than epsilon then normalized vector will be zero

Vector2 vector2_make(float x, float y)
{
    Vector2 v;

    v.x = x;
    v.y = y;

    return v;
}

Vector2 vector2_lerp(Vector2 a, Vector2 b, float t)
{
    Vector2 lerp;

    lerp = vector2_make(a.x + t * (b.x - a.x), a.y + t * (b.y - a.y));

    return lerp;
}

Vector4 vector4_make(float x, float y, float z, float w)
{
    Vector4 v;

    v.x = x;
    v.y = y;
    v.z = z;
    v.w = w;

    return v;
}

Vector4 vector4_lerp(Vector4 a, Vector4 b, float t)
{
    Vector4 lerp;

    lerp = vector4_make(a.x + t * (b.x - a.x),
                        a.y + t * (b.y - a.y),
                        a.z + t * (b.z - a.z),
                        a.w + t * (b.w - a.w));

    return lerp;
}

Vector3 vector3_make(float x, float y, float z)
{
    Vector3 v;

    v.x = x;
    v.y = y;
    v.z = z;

    return v;
}

Vector3 vector3_add(Vector3 a, Vector3 b)
{
    Vector3 v;

    v = vector3_make(a.x + b.x, a.y + b.y, a.z + b.z);

    return v;
}

Vector3 vector3_sub(Vector3 a, Vector3 b)
{
    Vector3 v;

    v = vector3_make(a.x - b.x, a.y - b.y, a.z - b.z);

    return v;
}

Vector3 vector3_scale(Vector3 v, float c)
{
    Vector3 scaled_v;

    scaled_v = vector3_make(v.x * c, v.y * c, v.z * c);

    return scaled_v;
}

float vector3_dot(Vector3 a, Vector3 b)
{
    float dot_product;

    dot_product = a.x * b.x + a.y * b.y + a.z * b.z;

    return dot_product;
}

Vector3 vector3_cross(Vector3 a, Vector3 b)
{
    Vector3 v;

    v = vector3_make(
        a.y * b.z - a.z * b.y,
        a.z * b.x - a.x * b.z,
        a.x * b.y - a.y * b.x);

    return v;
}

float vector3_length(Vector3 v)
{
    float length;

    length = sqrtf(vector3_dot(v, v));

    return length;
}

Vector3 vector3_normalize(Vector3 v)
{
    float length;
    Vector3 normalized;

    length = vector3_length(v);

    if (length < EPSILON)
    {
        normalized = vector3_make(0.0f, 0.0f, 0.0f);
    }
    else
    {
        normalized = vector3_scale(v, 1.0f / length);
    }

    return normalized;
}

Vector3 vector3_lerp(Vector3 a, Vector3 b, float t)
{
    Vector3 lerp;

    lerp = vector3_make(a.x + t * (b.x - a.x), a.y + t * (b.y - a.y), a.z + t * (b.z - a.z));

    return lerp;
}
