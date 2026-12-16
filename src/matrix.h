#pragma once
#include "vector.h"

typedef struct {
    float m[4][4];
} mat4_t;

mat4_t mat4_identity(void);
mat4_t mat4_translate(float tx, float ty, float tz);
mat4_t mat4_rotate_x(float angle);
mat4_t mat4_rotate_y(float angle);
mat4_t mat4_rotate_z(float angle);
vec4_t mat4_mul_vec4(mat4_t m, vec4_t v);
mat4_t mat4_mul(mat4_t a, mat4_t b);
mat4_t mat4_perspective(float fov, float aspect, float znear, float zfar);
vec4_t mat4_mul_vec4_project(mat4_t proj, vec4_t v);
