#include "mesh.h"

#include <stdio.h>
#include <stdlib.h>

#define INIT_VERTEX_CAPACITY 32
#define INIT_TRIANGLE_CAPACITY 64

static int mesh_grow_vertices_array(Mesh *mesh)
{
    int is_valid;
    int new_capacity;
    MeshVertex *temp_array;

    is_valid = 1;

    if (mesh->vertex_count == mesh->vertex_capacity)
    {
        new_capacity = mesh->vertex_capacity * 2;
        temp_array = (MeshVertex*)realloc(mesh->vertices, new_capacity * sizeof(MeshVertex));

        if (temp_array == NULL)
        {
            printf("Could not allocate memory for the mesh vertices array\n");
            is_valid = 0;
        }
        else
        {
            mesh->vertices = temp_array;
            mesh->vertex_capacity = new_capacity;
        }
    }

    return is_valid;
}

static int mesh_grow_triangles_array(Mesh *mesh)
{
    int is_valid;
    int new_capacity;
    MeshTriangle *temp_array;

    is_valid = 1;

    if (mesh->triangle_count == mesh->triangle_capacity)
    {
        new_capacity = mesh->triangle_capacity * 2;
        temp_array = (MeshTriangle*)realloc(mesh->triangles, new_capacity * sizeof(MeshTriangle));

        if (temp_array == NULL)
        {
            printf("Could not allocate memory for the mesh triangles array\n");
            is_valid = 0;
        }
        else
        {
            mesh->triangles = temp_array;
            mesh->triangle_capacity = new_capacity;
        }
    }

    return is_valid;
}

static int mesh_is_vertex_index(const Mesh *mesh, int index)
{
    int is_valid;

    is_valid = 0;

    if (-1 < index && index < mesh->vertex_count)
    {
        is_valid = 1;
    }

    return is_valid;
}

// vertices are taken ccw
// returns 1 or 0, if 0, in the vertices array can be left processed vertices
// uv order: bottom-left, bottom-right, top-right, top-left
static int mesh_add_quad(Mesh *mesh, Vector3 p0, Vector3 p1, Vector3 p2, Vector3 p3, uint32_t color)
{
    Vector2 uv0, uv1, uv2, uv3;
    int i0, i1, i2, i3;
    int t0, t1;
    int is_valid;

    is_valid = 0;

    uv0 = vector2_make(0.0f, 1.0f);
    uv1 = vector2_make(1.0f, 1.0f);
    uv2 = vector2_make(1.0f, 0.0f);
    uv3 = vector2_make(0.0f, 0.0f);

    i0 = mesh_add_vertex(mesh, p0, uv0);
    i1 = mesh_add_vertex(mesh, p1, uv1);
    i2 = mesh_add_vertex(mesh, p2, uv2);
    i3 = mesh_add_vertex(mesh, p3, uv3);

    if (i0 != -1 && i1 != -1 && i2 != -1 && i3 != -1)
    {
        t0 = mesh_add_triangle(mesh, i0, i1, i2, color);
        t1 = mesh_add_triangle(mesh, i0, i2, i3, color);

        if (t0 != -1 && t1 != -1)
        {
            is_valid = 1;
        }
    }

    return is_valid;
}

void mesh_shutdown(Mesh *mesh)
{
    if (mesh != NULL)
    {
        free(mesh->vertices);
        mesh->vertices = NULL;
        mesh->vertex_count = 0;
        mesh->vertex_capacity = 0;

        free(mesh->triangles);
        mesh->triangles = NULL;
        mesh->triangle_count = 0;
        mesh->triangle_capacity = 0;
    }
}

int mesh_init(Mesh *mesh)
{
    int is_valid;

    is_valid = 1;

    if (mesh != NULL)
    {
        mesh->vertex_capacity = INIT_VERTEX_CAPACITY;
        mesh->vertex_count = 0;
        mesh->vertices = (MeshVertex*)malloc(mesh->vertex_capacity * sizeof(MeshVertex));

        if (mesh->vertices != NULL)
        {
            mesh->triangle_capacity = INIT_TRIANGLE_CAPACITY;
            mesh->triangle_count = 0;
            mesh->triangles = (MeshTriangle *)malloc(mesh->triangle_capacity * sizeof(MeshTriangle));

            if (mesh->triangles == NULL)
            {
                printf("Could not allocate memory for the mesh triangles array\n");
                mesh_shutdown(mesh);
                is_valid = 0;
            }
        }
        else
        {
            printf("Could not allocate memory for the mesh vertices array\n");
            mesh_shutdown(mesh);
            is_valid = 0;
        }
    }
    else
    {
        printf("Mesh is null\n");
        is_valid = 0;
    }

    return is_valid;
}

int mesh_add_vertex(Mesh *mesh, Vector3 position, Vector2 uv)
{
    int index;

    index = -1;

    if (mesh != NULL && mesh_grow_vertices_array(mesh))
    {
        index = mesh->vertex_count;
        mesh->vertices[index].position = position;
        mesh->vertices[index].uv = uv;
        mesh->vertex_count++;
    }

    return index;
}

int mesh_add_triangle(Mesh *mesh, int a, int b, int c, uint32_t color)
{
    MeshTriangle mesh_triangle;
    int index;

    index = -1;

    if (mesh != NULL &&
        mesh_is_vertex_index(mesh, a) &&
        mesh_is_vertex_index(mesh, b) &&
        mesh_is_vertex_index(mesh, c))
    {
        if (mesh_grow_triangles_array(mesh))
        {
            mesh_triangle.a = a;
            mesh_triangle.b = b;
            mesh_triangle.c = c;
            mesh_triangle.color = color;

            index = mesh->triangle_count;
            mesh->triangles[index] = mesh_triangle;
            mesh->triangle_count++;
        }
    }

    return index;
}

int mesh_add_box(Mesh *mesh, Vector3 center, Vector3 half_size, const uint32_t colors[6])
{
    Vector3 corners[8];
    float x, y, z;
    int i, is_valid;

    for (i = 0; i < 8; i++)
    {
        if (i & 1)
            x = center.x + half_size.x;
        else
            x = center.x - half_size.x;

        if (i & 2)
            y = center.y + half_size.y;
        else
            y = center.y - half_size.y;

        if (i & 4)
            z = center.z + half_size.z;
        else
            z = center.z - half_size.z;

        corners[i] = vector3_make(x, y, z);
    }

    // +z
    is_valid = mesh_add_quad(
        mesh, corners[4], corners[5], corners[7], corners[6], colors[0]);

    // -z
    is_valid = is_valid && mesh_add_quad(
        mesh, corners[1], corners[0], corners[2], corners[3], colors[1]);

    // +x
    is_valid = is_valid && mesh_add_quad(
        mesh, corners[5], corners[1], corners[3], corners[7], colors[2]);

    // -x
    is_valid = is_valid && mesh_add_quad(
        mesh, corners[0], corners[4], corners[6], corners[2], colors[3]);

    // +y
    is_valid = is_valid && mesh_add_quad(
        mesh, corners[6], corners[7], corners[3], corners[2], colors[4]);

    // -y
    is_valid = is_valid && mesh_add_quad(
        mesh, corners[0], corners[1], corners[5], corners[4], colors[5]);

    return is_valid;
}
