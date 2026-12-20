#pragma once
#include <stdint.h>
#include "vector.h"

typedef struct {
    vec3_t direction;
    float ambient;
} light_t;

float light_intensity(light_t light, vec3_t normal);

uint32_t light_apply_intensity(uint32_t color, float k);
