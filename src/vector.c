#include <math.h>
#include "vector.h"

vec2_t vec2_add(vec2_t a, vec2_t b) {
    return (vec2_t) { 
        a.x + b.x, 
        a.y + b.y
    };
}

vec2_t vec2_sub(vec2_t a, vec2_t b) {
    return (vec2_t) { 
        a.x - b.x, 
        a.y - b.y
    };
}

vec2_t vec2_mul(vec2_t v, float s) {
    return (vec2_t) { 
        v.x * s, 
        v.y * s 
    };
}

float  vec2_length(vec2_t v) {
    return sqrtf(v.x * v.x + v.y * v.y);
}


vec3_t vec3_add(vec3_t a, vec3_t b) {
    return (vec3_t) { 
        a.x + b.x, 
        a.y + b.y, 
        a.z + b.z
    };
}

vec3_t vec3_sub(vec3_t a, vec3_t b) {
    return (vec3_t) { 
        a.x - b.x, 
        a.y - b.y, 
        a.z - b.z
    };
}

vec3_t vec3_mul(vec3_t v, float s) {
    return (vec3_t) { 
        v.x * s, 
        v.y * s, 
        v.z * s 
    };
}

vec3_t vec3_div(vec3_t v, float s)  {
    return (vec3_t) { 
        v.x / s, 
        v.y / s, 
        v.z / s 
    };
}

float  vec3_dot(vec3_t a, vec3_t b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

vec3_t vec3_cross(vec3_t a, vec3_t b) {
    return (vec3_t) { 
        a.y * b.z - a.z * b.y, 
        a.z * b.x - a.x * b.z, 
        a.x * b.y - a.y * b.x 
    };
}

float  vec3_length(vec3_t v) {
    return sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
}

vec3_t vec3_normalize(vec3_t v) {
    float length = vec3_length(v);
    if (length == 0) return v;
    return (vec3_t) { 
        v.x / length, 
        v.y / length, 
        v.z / length 
    };
}


vec3_t vec3_rotate_x(vec3_t v, float angle) {
    float s = sinf(angle);
    float c = cosf(angle);
    return (vec3_t) { 
        v.x, 
        v.y * c - v.z * s, 
        v.y * s + v.z * c 
    };
}

vec3_t vec3_rotate_y(vec3_t v, float angle) {
    float s = sinf(angle);
    float c = cosf(angle);
    return (vec3_t) {
        v.x * c + v.z * s,
        v.y,
        (-v.x) * s + v.z * c 
    };
}

vec3_t vec3_rotate_z(vec3_t v, float angle) {
    float s = sinf(angle);
    float c = cosf(angle);
    return (vec3_t) {
        v.x * c - v.y * s,
        v.x * s + v.y * c,
        v.z 
    };
}



vec4_t vec4_from_vec3(vec3_t v) {
    return (vec4_t) {
        v.x,
        v.y,
        v.z,
        1.0f
    };
}

vec3_t vec3_from_vec4(vec4_t v) {
    return (vec3_t) {
        v.x,
        v.y,
        v.z
    };
}