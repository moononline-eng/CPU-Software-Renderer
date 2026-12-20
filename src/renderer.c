#include <math.h>
#include "renderer.h"
#include "display.h"
#include "draw.h"

mat4_t renderer_projection(void) {
    float fov = 2.0f * atanf(RENDERER_TAN_HALF_FOV);
    float aspect = (float)HEIGHT / (float)WIDTH;
    return mat4_perspective(fov, aspect, 0.1f, 100.0f);
}

light_t renderer_default_light(void) {
    // Light shining from the top left
    return (light_t){
        .direction = vec3_normalize((vec3_t){ 1.0f, -1.0f, 1.0f }),
        .ambient = 0.2f
    };
}

void render_mesh(const mesh_t *mesh, mat4_t world, mat4_t proj, light_t light, uint32_t color) {
    vec3_t camera = { 0, 0, 0 };

    for (int i = 0; i < mesh->face_count; i++) {
        face_t face = mesh->faces[i];
        int indices[3] = { face.a, face.b, face.c };

        vec3_t transformed[3];
        for (int j = 0; j < 3; j++) {
            vec4_t v = mat4_mul_vec4(world, vec4_from_vec3(mesh->vertices[indices[j] - 1]));
            transformed[j] = vec3_from_vec4(v);
        }

        // Backface culling: skip triangles facing away from the camera
        vec3_t a = transformed[0], b = transformed[1], c = transformed[2];
        vec3_t normal = vec3_cross(vec3_sub(b, a), vec3_sub(c, a));
        vec3_t to_camera = vec3_sub(camera, a);
        if (vec3_dot(normal, to_camera) < 0) {
            continue;
        }

        // Flat shading
        float intensity = light_intensity(light, normal);
        uint32_t shaded = light_apply_intensity(color, intensity);

        vec2_t projected[3];
        for (int j = 0; j < 3; j++) {
            vec4_t v = mat4_mul_vec4_project(proj, vec4_from_vec3(transformed[j]));
            projected[j] = (vec2_t){
                (v.x + 1.0f) * WIDTH / 2.0f,
                (1.0f - v.y) * HEIGHT / 2.0f
            };
        }

        draw_filled_triangle(
            (int)projected[0].x, (int)projected[0].y,
            (int)projected[1].x, (int)projected[1].y,
            (int)projected[2].x, (int)projected[2].y,
            shaded
        );
    }
}
