#include "matrix.h"
#include <math.h>

mat4_t mat4_identity(void) {
    return (mat4_t){{
        { 1, 0, 0, 0 },
        { 0, 1, 0, 0 },
        { 0, 0, 1, 0 },
        { 0, 0, 0, 1 },
    }};
}

mat4_t mat4_translate(float tx, float ty, float tz) {
    mat4_t m = mat4_identity();
    m.m[0][3] = tx;
    m.m[1][3] = ty;
    m.m[2][3] = tz;
    return m;
}

vec4_t mat4_mul_vec4(mat4_t m, vec4_t v) {
    return (vec4_t){
        m.m[0][0] * v.x + m.m[0][1] * v.y + m.m[0][2] * v.z + m.m[0][3] * v.w,
        m.m[1][0] * v.x + m.m[1][1] * v.y + m.m[1][2] * v.z + m.m[1][3] * v.w,
        m.m[2][0] * v.x + m.m[2][1] * v.y + m.m[2][2] * v.z + m.m[2][3] * v.w,
        m.m[3][0] * v.x + m.m[3][1] * v.y + m.m[3][2] * v.z + m.m[3][3] * v.w,
    };
}

mat4_t mat4_rotate_x(float angle) {
    float c = cosf(angle), s = sinf(angle);
    mat4_t m = mat4_identity();
    m.m[1][1] =  c;  m.m[1][2] = -s;
    m.m[2][1] =  s;  m.m[2][2] =  c;
    return m;
}

mat4_t mat4_rotate_y(float angle) {
    float c = cosf(angle), s = sinf(angle);
    mat4_t m = mat4_identity();
    m.m[0][0] =  c;  m.m[0][2] =  s;
    m.m[2][0] = -s;  m.m[2][2] =  c;
    return m;
}

mat4_t mat4_rotate_z(float angle) {
    float c = cosf(angle), s = sinf(angle);
    mat4_t m = mat4_identity();
    m.m[0][0] =  c;  m.m[0][1] = -s;
    m.m[1][0] =  s;  m.m[1][1] =  c;
    return m;
}