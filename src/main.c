#include <stdlib.h>
#include <stdbool.h>
#include <SDL3/SDL.h>
#include <math.h>
#include "display.h"
#include "draw.h"
#include "vector.h"
#include "mesh.h"
#include "matrix.h"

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
    
    float angle = 0.0f;
    mat4_t translate = mat4_translate(0.0f, 0.0f, 5.0f);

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
        
        for (int i = 0; i < N_CUBE_EDGES; i++) {
            edge_t edge = cube_edges[i];
            int indices[2] = { edge.a, edge.b };
            vec2_t projected[2];

            for (int j = 0; j < 2; j++) {
                vec4_t v = vec4_from_vec3(cube_vertices[indices[j] - 1]);
                v = mat4_mul_vec4(rotate_x, v);
                v = mat4_mul_vec4(rotate_y, v);
                v = mat4_mul_vec4(translate, v);
                projected[j] = project(vec3_from_vec4(v));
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
