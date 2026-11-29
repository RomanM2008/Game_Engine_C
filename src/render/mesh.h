#pragma once

#include "../core/vector.h"

#include <stdint.h>

typedef struct
{
    int a;
    int b;
    int c;
    uint32_t color;
} MeshTriangle;

typedef struct
{
    Vector3 position;
    Vector2 uv;
} MeshVertex;

typedef struct Mesh
{
    MeshVertex *vertices;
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
// uv (0, 0) is located in the top-left corner. u goes right, v goes down
int mesh_add_vertex(Mesh *mesh, Vector3 position, Vector2 uv);

// returns index of a new triangle or -1 if fails
// if index is out of range -1 returned
// triangle's vertices are taken ccw
// mesh must be initialized
int mesh_add_triangle(Mesh *mesh, int a, int b, int c, uint32_t color);

// vertices are taken ccw
// returns 1 or 0, if 0, in the vertices array can be left processed vertices
// uv order: bottom-left, bottom-right, top-right, top-left
int mesh_add_quad(Mesh *mesh, Vector3 p0, Vector3 p1, Vector3 p2, Vector3 p3, uint32_t color);

// half_size must be > 0 for all axis
// mesh must be initialized
// every face has 4 vertices so there is 24 vertices for all box
// returns 1 if success and 0 if fails (mesh must be shutdown after)
// colors has 6 colors in ARGB in this order (+z -z +x -x +y -y)
int mesh_add_box(Mesh *mesh, Vector3 center, Vector3 half_size, const uint32_t colors[6]);
