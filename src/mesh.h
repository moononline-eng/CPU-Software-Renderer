// mesh.h
#pragma once
#include "vector.h"

typedef struct {
    int a, b, c;
} face_t;

typedef struct {
    int a, b;
} edge_t;

#define N_CUBE_EDGES    12
#define N_CUBE_VERTICES 8
#define N_CUBE_FACES    12

extern edge_t cube_edges[N_CUBE_EDGES];
extern vec3_t cube_vertices[N_CUBE_VERTICES];
extern face_t cube_faces[N_CUBE_FACES];