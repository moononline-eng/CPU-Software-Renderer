#include <stdlib.h>
#include <stdbool.h>
#include <SDL3/SDL.h>
#include <assert.h>
#include <math.h>
#include "display.h"
#include "draw.h"
#include "fire.h"
#include "vector.h"
#include "mesh.h"

static const float fov_factor = 160.0f;

static vec2_t project(vec3_t v) {
    return (vec2_t){
        (v.x * fov_factor) / v.z + WIDTH / 2.0f,
        (v.y * fov_factor) / v.z + HEIGHT / 2.0f
    };
}

int main(void) {
    const double target_framerate = 60.0;
    const double target_frame = 1.0 / target_framerate;
    if (!display_init("CPU Renderer", 4)) {
        return EXIT_FAILURE;
    }
    
    float angle = 0.00f;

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
        
        for (int i = 0; i < N_CUBE_EDGES; i++) {
            edge_t edge = cube_edges[i];
            int indices[2] = { edge.a, edge.b };
            vec2_t projected[2];

            for (int j = 0; j < 2; j++) {
                vec3_t v = cube_vertices[indices[j] - 1];
                v = vec3_rotate_x(v, angle);
                v = vec3_rotate_y(v, angle);
                v.z += 5.0f;
                projected[j] = project(v);
            }

            draw_line(
                (int)projected[0].x, (int)projected[0].y,
                (int)projected[1].x, (int)projected[1].y,
                0x00FF00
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
