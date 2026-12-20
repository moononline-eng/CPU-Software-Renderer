#pragma once
#include <stdbool.h>
#include "vector.h"

typedef struct {
    int a, b, c;   // vertex numbers, starting at 1 like .obj files
} face_t;

typedef struct {
    vec3_t *vertices;
    int vertex_count;
    int vertex_capacity;

    face_t *faces;
    int face_count;
    int face_capacity;
} mesh_t;

// Reads "v" and "f" lines from an .obj file. Returns false if the file can't be opened.
// Prints nothing: the caller reports success or failure.
bool mesh_load_obj(mesh_t *mesh, const char *path);
void mesh_free(mesh_t *mesh);
