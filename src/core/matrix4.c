#include "matrix4.h"

#include <string.h>
#include <math.h>

// returns zero matrix
static Matrix4 matrix4_zero(void)
{
    Matrix4 zero_matrix;

    memset(zero_matrix.m, 0, sizeof(zero_matrix.m));

    return zero_matrix;
}

Matrix4 matrix4_identity(void)
{
    Matrix4 identity_matrix;
    int i;

    identity_matrix = matrix4_zero();

    for (i = 0; i < 4; i++)
    {
        identity_matrix.m[i][i] = 1.0f;
    }

    return identity_matrix;
}

Matrix4 matrix4_multiply(Matrix4 a, Matrix4 b)
{
    Matrix4 product;
    int i, j, k;

    for (i = 0; i < 4; i++)
    {
        for (j = 0; j < 4; j++)
        {
            product.m[i][j] = 0.0f;
            for (k = 0; k < 4; k++)
            {
                product.m[i][j] += a.m[i][k] * b.m[k][j];
            }
        }
    }

    return product;
}

Vector4 matrix4_multiply_vector4(Matrix4 m, Vector4 v)
{
    Vector4 product;

    product = vector4_make(
        m.m[0][0] * v.x + m.m[0][1] * v.y + m.m[0][2] * v.z + m.m[0][3] * v.w,
        m.m[1][0] * v.x + m.m[1][1] * v.y + m.m[1][2] * v.z + m.m[1][3] * v.w,
        m.m[2][0] * v.x + m.m[2][1] * v.y + m.m[2][2] * v.z + m.m[2][3] * v.w,
        m.m[3][0] * v.x + m.m[3][1] * v.y + m.m[3][2] * v.z + m.m[3][3] * v.w);

    return product;
}

Matrix4 matrix4_translate(Vector3 t)
{
    Matrix4 translate;

    translate = matrix4_identity();
    translate.m[0][3] = t.x;
    translate.m[1][3] = t.y;
    translate.m[2][3] = t.z;

    return translate;
}

Matrix4 matrix4_scale(Vector3 s)
{
    Matrix4 scale;

    scale = matrix4_zero();
    scale.m[0][0] = s.x;
    scale.m[1][1] = s.y;
    scale.m[2][2] = s.z;
    scale.m[3][3] = 1.0f;

    return scale;
}

Matrix4 matrix4_rotate_y(float angle)
{
    Matrix4 rotation;
    float cos_angle;
    float sin_angle;

    cos_angle = cosf(angle);
    sin_angle = sinf(angle);

    rotation = matrix4_identity();
    rotation.m[0][0] = cos_angle;
    rotation.m[0][2] = sin_angle;
    rotation.m[2][0] = -sin_angle;
    rotation.m[2][2] = cos_angle;

    return rotation;
}

Matrix4 matrix4_rotate_x(float angle)
{
    Matrix4 rotation;
    float cos_angle;
    float sin_angle;

    cos_angle = cosf(angle);
    sin_angle = sinf(angle);

    rotation = matrix4_identity();
    rotation.m[1][1] = cos_angle;
    rotation.m[2][1] = sin_angle;
    rotation.m[1][2] = -sin_angle;
    rotation.m[2][2] = cos_angle;

    return rotation;
}

Matrix4 matrix4_perspective(float fov_y, float aspect, float near_plane, float far_plane)
{
    Matrix4 perspective;
    float focal;
    float range_inverse;

    perspective = matrix4_zero();
    focal = 1.0f / tanf(fov_y * 0.5f);
    range_inverse = 1.0f / (near_plane - far_plane);

    perspective.m[0][0] = focal / aspect;
    perspective.m[1][1] = focal;
    perspective.m[2][2] = (near_plane + far_plane) * range_inverse;
    perspective.m[2][3] = 2.0f * far_plane * near_plane * range_inverse;
    perspective.m[3][2] = -1.0f;

    return perspective;
}

Matrix4 matrix4_look_at(Vector3 eye, Vector3 target, Vector3 up)
{
    Vector3 x_axis;
    Vector3 y_axis;
    Vector3 z_axis;
    Matrix4 look_at;

    look_at = matrix4_zero();
    z_axis = vector3_normalize(vector3_sub(eye, target));
    x_axis = vector3_normalize(vector3_cross(up, z_axis));
    y_axis = vector3_cross(z_axis, x_axis);

    look_at.m[0][0] = x_axis.x;  look_at.m[0][1] = x_axis.y;  look_at.m[0][2] = x_axis.z;
    look_at.m[1][0] = y_axis.x;  look_at.m[1][1] = y_axis.y;  look_at.m[1][2] = y_axis.z;
    look_at.m[2][0] = z_axis.x;  look_at.m[2][1] = z_axis.y;  look_at.m[2][2] = z_axis.z;

    look_at.m[0][3] = -vector3_dot(x_axis, eye);
    look_at.m[1][3] = -vector3_dot(y_axis, eye);
    look_at.m[2][3] = -vector3_dot(z_axis, eye);

    look_at.m[3][3] = 1.0f;

    return look_at;
}
