#include <stdlib.h>
#include <stdbool.h>
#include <SDL3/SDL.h>
#include <assert.h>
#include "display.h"
#include "draw.h"
#include "fire.h"
#include "vector.h"

#define N_POINTS (9 * 9 * 9)
static vec3_t points[N_POINTS];

int main(void) {
    const double target_framerate = 60.0;
    const double target_frame = 1.0 / target_framerate;
    if (!display_init("CPU Renderer", 4)) {
        return EXIT_FAILURE;
    }
    int i = 0;
    for (float x = -1; x <= 1; x += 0.25f) {
        for (float y = -1; y <= 1; y += 0.25f) {
            for (float z = -1; z <= 1; z += 0.25f) {
                points[i++] = (vec3_t) {x, y, z};
            }
        }
    }

    float angle = 0.0f;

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
        for (int p = 0; p < N_POINTS; p++) {
            vec3_t v = vec3_rotate_y(vec3_rotate_x(points[p], angle), angle);
            v.z += 5.0f;   
            float fov = 160.0f;
            int sx = (int)(v.x * fov / v.z) + WIDTH / 2;
            int sy = (int)(v.y * fov / v.z) + HEIGHT / 2;
            put_pixel(sx, sy, 0xFFFF00);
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
