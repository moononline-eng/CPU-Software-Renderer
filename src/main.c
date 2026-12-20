#include <stdlib.h>
#include <stdbool.h>
#include <SDL3/SDL.h>
#include <math.h>
#include "display.h"
#include "draw.h"
#include "vector.h"
#include "mesh.h"
#include "matrix.h"
#include "light.h"

static const uint32_t face_colors[6] = {
    0xFF4040, 0x40FF40, 0x4040FF, 0xFFFF40, 0xFF40FF, 0x40FFFF
};

int main(void) {
    const double target_framerate = 60.0;
    const double target_frame = 1.0 / target_framerate;
    if (!display_init("CPU Renderer", 4)) {
        return EXIT_FAILURE;
    }
    
    float angle = 0.0f;
    float fov = 2.0f * atanf(0.6f);
    float aspect = (float)HEIGHT / (float)WIDTH;
    mat4_t proj = mat4_perspective(fov, aspect, 0.1f, 100.0f);
    mat4_t translate = mat4_translate(0.0f, 0.0f, 5.0f);

    // Light shining from top left
    light_t light = {
        .direction = vec3_normalize((vec3_t){ 1.0f, -1.0f, 1.0f }),
        .ambient = 0.2f
    };

    bool is_running = true;
    while (is_running) {
        uint64_t start = SDL_GetPerformanceCounter();

        // Poll all events
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                is_running = false;
            }
        }

        clear(0x000000);

        angle += 0.01f;
        mat4_t rotate_x = mat4_rotate_x(angle);
        mat4_t rotate_y = mat4_rotate_y(angle);

        mat4_t world = mat4_identity();

        world = mat4_mul(rotate_x, world);
        world = mat4_mul(rotate_y, world);
        world = mat4_mul(translate, world);

        vec3_t camera = { 0, 0, 0 };
        
        for (int i = 0; i < N_CUBE_FACES; i++) {
            face_t face = cube_faces[i];
            int indices[3] = { face.a, face.b, face.c };

            vec3_t transformed[3]; 
            for (int j = 0; j < 3; j++) {
                vec4_t v = mat4_mul_vec4(world, vec4_from_vec3(cube_vertices[indices[j] - 1]));
                transformed[j] = vec3_from_vec4(v);
            }

            // Backface culling
            vec3_t a = transformed[0], b = transformed[1], c = transformed[2];
            vec3_t normal = vec3_cross(vec3_sub(b, a), vec3_sub(c, a));
            vec3_t to_camera = vec3_sub(camera, a);

            // Skip triangles facing away from the camera
            if (vec3_dot(normal, to_camera) < 0) {
                continue;
            }

            // Flat shading
            float intensity = light_intensity(light, normal);
            uint32_t color = light_apply_intensity(face_colors[i / 2], intensity);

            vec2_t projected[3];
            for (int j = 0; j < 3; j++) {
                vec4_t v = mat4_mul_vec4_project(proj, vec4_from_vec3(transformed[j]));
                projected[j] = (vec2_t) {
                    (v.x + 1.0f) * WIDTH / 2.0f,
                    (1.0f - v.y) * HEIGHT / 2.0f
                };
            }
            
            draw_filled_triangle(
                (int)projected[0].x, (int)projected[0].y,
                (int)projected[1].x, (int)projected[1].y,
                (int)projected[2].x, (int)projected[2].y,
                color
            );
        }
                
        display_present();

        uint64_t end = SDL_GetPerformanceCounter();
        double elapsed = (double)(end - start) / (double)SDL_GetPerformanceFrequency();

        // Cap to target fps
        if (elapsed < target_frame) {
            SDL_Delay((Uint32)((target_frame - elapsed) * 1000));
        }
    }

    display_shutdown();
    return EXIT_SUCCESS;
}
