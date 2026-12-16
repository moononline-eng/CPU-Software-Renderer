#include "mesh.h"

vec3_t cube_vertices[N_CUBE_VERTICES] = {
    { -1, -1, -1 },  // 1
    { -1,  1, -1 },  // 2
    {  1,  1, -1 },  // 3
    {  1, -1, -1 },  // 4
    {  1,  1,  1 },  // 5
    {  1, -1,  1 },  // 6
    { -1,  1,  1 },  // 7
    { -1, -1,  1 },  // 8
};

face_t cube_faces[N_CUBE_FACES] = {
    { 1, 2, 3 }, { 1, 3, 4 },   // front
    { 4, 3, 5 }, { 4, 5, 6 },   // right
    { 6, 5, 7 }, { 6, 7, 8 },   // back
    { 8, 7, 2 }, { 8, 2, 1 },   // left
    { 2, 7, 5 }, { 2, 5, 3 },   // bottom
    { 6, 8, 1 }, { 6, 1, 4 },   // top
};

edge_t cube_edges[N_CUBE_EDGES] = {
    { 1, 2 }, { 2, 3 }, { 3, 4 }, { 4, 1 },   // front square
    { 6, 5 }, { 5, 7 }, { 7, 8 }, { 8, 6 },   // back square
    { 1, 8 }, { 2, 7 }, { 3, 5 }, { 4, 6 },   // front-to-back connections
};