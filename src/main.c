#include <stdio.h>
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

static const uint32_t mesh_color = 0xC8C8C8;

int main() {
    const char *model_path = "assets/stanford-bunny.obj";
    mesh_t mesh;
    if (!mesh_load_obj(&mesh, model_path)) {
        return EXIT_FAILURE;
    }

    const double target_framerate = 60.0;
    const double target_frame = 1.0 / target_framerate;
    if (!display_init("CPU Renderer", 1)) {
        mesh_free(&mesh);
        return EXIT_FAILURE;
    }

    float angle = 0.0f;
    float fov = 2.0f * atanf(0.6f);
    float aspect = (float)HEIGHT / (float)WIDTH;
    mat4_t proj = mat4_perspective(fov, aspect, 0.1f, 100.0f);
    mat4_t translate = mat4_translate(0.0f, -0.1f, 0.3f);

    // Light shining from top left
    light_t light = {
        .direction = vec3_normalize((vec3_t){ 1.0f, -1.0f, 1.0f }),
        .ambient = 0.2f
    };

    uint64_t fps_timer = SDL_GetPerformanceCounter();
    int fps_frames = 0;
    double render_time_total = 0.0;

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
        //mat4_t rotate_x = mat4_rotate_x(angle);
        mat4_t rotate_y = mat4_rotate_y(angle);

        mat4_t world = mat4_identity();

        //world = mat4_mul(rotate_x, world);
        world = mat4_mul(rotate_y, world);
        world = mat4_mul(translate, world);

        vec3_t camera = { 0, 0, 0 };
        
        for (int i = 0; i < mesh.face_count; i++) {
            face_t face = mesh.faces[i];
            int indices[3] = { face.a, face.b, face.c };

            vec3_t transformed[3]; 
            for (int j = 0; j < 3; j++) {
                vec4_t v = mat4_mul_vec4(world, vec4_from_vec3(mesh.vertices[indices[j] - 1]));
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
            uint32_t color = light_apply_intensity(mesh_color, intensity);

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

        // FPS counter
        fps_frames++;
        render_time_total += elapsed;
        double since_update = (double)(SDL_GetPerformanceCounter() - fps_timer) / (double)SDL_GetPerformanceFrequency();
        if (since_update >= 0.5) {
            char title[128];
            snprintf(title, sizeof title, "CPU Renderer - %.0f FPS (render %.1f ms)",
                     fps_frames / since_update, render_time_total / fps_frames * 1000.0);
            display_set_title(title);

            fps_timer = SDL_GetPerformanceCounter();
            fps_frames = 0;
            render_time_total = 0.0;
        }
    }

    mesh_free(&mesh);
    display_shutdown();
    return EXIT_SUCCESS;
}
