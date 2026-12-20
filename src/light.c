#include "light.h"

float light_intensity(light_t light, vec3_t normal) {
    vec3_t n = vec3_normalize(normal);
    float diffuse = vec3_dot(n, vec3_mul(light.direction, -1.0f));
    if (diffuse < 0.0f) diffuse = 0.0f;

    return light.ambient + (1.0f - light.ambient) * diffuse;
}

uint32_t light_apply_intensity(uint32_t color, float k) {
    if (k < 0.0f) k = 0.0f;
    if (k > 1.0f) k = 1.0f;

    uint32_t r = (uint32_t)(((color >> 16) & 0xFF) * k);
    uint32_t g = (uint32_t)(((color >> 8)  & 0xFF) * k);
    uint32_t b = (uint32_t)(( color        & 0xFF) * k);

    return (r << 16) | (g << 8) | b;
}
