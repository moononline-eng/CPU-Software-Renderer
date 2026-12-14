#include <stdlib.h>
#include <stdbool.h>
#include <SDL3/SDL.h>
#include <assert.h>
#include "display.h"
#include "draw.h"
#include "fire.h"
#include "vector.h"

int main(void) {
    const double target_framerate = 60.0;
    const double target_frame = 1.0 / target_framerate;
    assert(vec3_dot((vec3_t){1,2,3}, (vec3_t){4,5,6}) == 32.0f);
    vec3_t c = vec3_cross((vec3_t){1,0,0}, (vec3_t){0,1,0});
    assert(c.x == 0 && c.y == 0 && c.z == 1);
    vec3_t d = vec3_cross((vec3_t){0,0,1}, (vec3_t){1,0,0});   // catches bug #2
    assert(d.x == 0 && d.y == 1 && d.z == 0);
    if (!display_init("CPU Renderer", 4)) {
        return EXIT_FAILURE;
    }

    fire_init();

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
        fire_update();
        fire_draw();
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
