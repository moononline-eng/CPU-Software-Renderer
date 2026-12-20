#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <SDL3/SDL.h>
#include <math.h>
#include "display.h"
#include "draw.h"
#include "vector.h"
#include "mesh.h"
#include "matrix.h"
#include "light.h"
#include "renderer.h"
#include "benchmark.h"

static const uint32_t mesh_color = 0xC8C8C8;

int main(int argc, char *argv[]) {
    // --benchmark [models...]: time the renderer without opening a window
    if (argc > 1 && strcmp(argv[1], "--benchmark") == 0) {
        return benchmark_run(argc - 2, argv + 2);
    }

    const char *model_path = "assets/stanford-bunny.obj";
    mesh_t mesh;
    if (!mesh_load_obj(&mesh, model_path)) {
        fprintf(stderr, "Could not open %s\n", model_path);
        return EXIT_FAILURE;
    }
    printf("Loaded %s: %d vertices, %d triangles\n", model_path, mesh.vertex_count, mesh.face_count);

    const double target_framerate = 60.0;
    const double target_frame = 1.0 / target_framerate;
    if (!display_init("CPU Renderer", 1)) {
        mesh_free(&mesh);
        return EXIT_FAILURE;
    }

    float angle = 0.0f;
    mat4_t proj = renderer_projection();
    mat4_t translate = mat4_translate(0.0f, -0.1f, 0.3f);

    light_t light = renderer_default_light();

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

        render_mesh(&mesh, world, proj, light, mesh_color);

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
