#include <stdlib.h>
#include <stdbool.h>
#include <SDL3/SDL.h>
#include "display.h"
#include "draw.h"
#include "fire.h"

int main(void) {
    const double target_framerate = 60.0;
    const double target_frame = 1.0 / target_framerate;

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
