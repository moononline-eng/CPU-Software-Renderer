#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "mesh.h"

// Dynamic arrays: double the capacity when full, then append
static void push_vertex(mesh_t *m, vec3_t v) {
    if (m->vertex_count == m->vertex_capacity) {
        m->vertex_capacity = m->vertex_capacity ? m->vertex_capacity * 2 : 16;
        m->vertices = realloc(m->vertices, m->vertex_capacity * sizeof *m->vertices);
    }
    m->vertices[m->vertex_count++] = v;
}

static void push_face(mesh_t *m, face_t f) {
    if (m->face_count == m->face_capacity) {
        m->face_capacity = m->face_capacity ? m->face_capacity * 2 : 16;
        m->faces = realloc(m->faces, m->face_capacity * sizeof *m->faces);
    }
    m->faces[m->face_count++] = f;
}

// Parses a face line like "f 1 2 3", "f 1/4/2 2/5/2 3/6/2" or "f 1//1 2//1 3//1 4//1".
// Only the vertex number (before the first '/') is used. Faces with more than
// 3 corners are split into a fan of triangles: (1,2,3), (1,3,4), ...
static void parse_face(mesh_t *m, char *line) {
    int corners[64];
    int n = 0;

    for (char *tok = strtok(line + 1, " \t\r\n"); tok && n < 64; tok = strtok(NULL, " \t\r\n")) {
        int index = atoi(tok);   // atoi stops at the first '/'
        if (index < 1) return;   // negative or missing indices aren't supported
        corners[n++] = index;
    }

    for (int k = 1; k + 1 < n; k++) {
        push_face(m, (face_t){ corners[0], corners[k], corners[k + 1] });
    }
}

bool mesh_load_obj(mesh_t *mesh, const char *path) {
    FILE *file = fopen(path, "r");
    if (file == NULL) {
        fprintf(stderr, "Could not open %s\n", path);
        return false;
    }

    *mesh = (mesh_t){ 0 };
    char line[1024];

    while (fgets(line, sizeof line, file)) {
        if (line[0] == 'v' && line[1] == ' ') {
            vec3_t v;
            if (sscanf(line, "v %f %f %f", &v.x, &v.y, &v.z) == 3) {
                push_vertex(mesh, v);
            }
        } else if (line[0] == 'f' && line[1] == ' ') {
            parse_face(mesh, line);
        }
    }
    fclose(file);

    int kept = 0;
    for (int i = 0; i < mesh->face_count; i++) {
        face_t f = mesh->faces[i];
        if (f.a <= mesh->vertex_count && f.b <= mesh->vertex_count && f.c <= mesh->vertex_count) {
            mesh->faces[kept++] = f;
        }
    }
    mesh->face_count = kept;

    printf("Loaded %s: %d vertices, %d triangles\n", path, mesh->vertex_count, mesh->face_count);
    return true;
}

void mesh_free(mesh_t *mesh) {
    free(mesh->vertices);
    free(mesh->faces);
    *mesh = (mesh_t){ 0 };
}
