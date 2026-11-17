#pragma once

#include "vector.h"

#include <stdint.h>

typedef struct
{
    int a;
    int b;
    int c;
    uint32_t color;
} MeshTriangle;

typedef struct Mesh
{
    Vector3 *vertices;
    int vertex_count;
    int vertex_capacity;
    MeshTriangle *triangles;
    int triangle_count;
    int triangle_capacity;
} Mesh;

// works with partly initialized mesh
void mesh_shutdown(Mesh *mesh);

// requires memset before calling
// if it couldn't init, it uses shutdown and returns 0
// 1 return means success
int mesh_init(Mesh *mesh);

// returns index of a new vertex or -1 if fails
// mesh must be initialized
int mesh_add_vertex(Mesh *mesh, Vector3 position);

// returns index of a new triangle or -1 if fails
// if index is out of range -1 returned
// triangle's vertices are taken ccw
// mesh must be initialized
int mesh_add_triangle(Mesh *mesh, int a, int b, int c, uint32_t color);
