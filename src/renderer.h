#pragma once
#include <stdint.h>
#include "mesh.h"
#include "matrix.h"
#include "light.h"

// tan(fov / 2) for the vertical field of view used everywhere
#define RENDERER_TAN_HALF_FOV 0.6f

mat4_t renderer_projection(void);
light_t renderer_default_light(void);

// Draws every visible triangle of the mesh into the framebuffer:
// transform with world, backface culling, flat shading, projection, fill.
void render_mesh(const mesh_t *mesh, mat4_t world, mat4_t proj, light_t light, uint32_t color);
