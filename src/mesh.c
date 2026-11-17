#include "mesh.h"

#include <stdio.h>
#include <stdlib.h>

#define INIT_VERTEX_CAPACITY 32
#define INIT_TRIANGLE_CAPACITY 64

static int mesh_grow_vertices_array(Mesh *mesh)
{
    int is_valid;
    int new_capacity;
    Vector3 *temp_array;

    is_valid = 1;

    if (mesh->vertex_count == mesh->vertex_capacity)
    {
        new_capacity = mesh->vertex_capacity * 2;
        temp_array = (Vector3 *)realloc(mesh->vertices, new_capacity * sizeof(Vector3));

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
        temp_array = (MeshTriangle *)realloc(mesh->triangles, new_capacity * sizeof(MeshTriangle));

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
        mesh->vertices = (Vector3 *)malloc(mesh->vertex_capacity * sizeof(Vector3));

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

int mesh_add_vertex(Mesh *mesh, Vector3 position)
{
    int index;

    index = -1;

    if (mesh != NULL && mesh_grow_vertices_array(mesh))
    {
        index = mesh->vertex_count;
        mesh->vertices[index] = position;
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
