#include <stdio.h>
#include <SDL3/SDL.h>
#include <stdlib.h>
#include <stdint.h>

#define WIDTH 320
#define HEIGHT 200

#define FIRE_WIDTH WIDTH/2
#define FIRE_HEIGHT HEIGHT/2

uint32_t framebuffer[WIDTH * HEIGHT];
uint8_t fire_buffer[FIRE_WIDTH * FIRE_HEIGHT];

static const uint32_t fire_palette[37] = {
    0x070707, 0x1F0707, 0x2F0F07, 0x470F07, 0x571707, 0x671F07,
    0x771F07, 0x8F2707, 0x9F2F07, 0xAF3F07, 0xBF4707, 0xC74707,
    0xDF4F07, 0xDF5707, 0xDF5707, 0xD75F07, 0xD75F07, 0xD7670F,
    0xCF6F0F, 0xCF770F, 0xCF7F0F, 0xCF8717, 0xC78717, 0xC78F17,
    0xC7971F, 0xBF9F1F, 0xBF9F1F, 0xBFA727, 0xBFA727, 0xBFAF2F,
    0xB7AF2F, 0xB7B72F, 0xB7B737, 0xCFCF6F, 0xDFDF9F, 0xEFEFC7,
    0xFFFFFF
};

void put_pixel(int x, int y, uint32_t color) {
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) {
        return;
    }
    framebuffer[(WIDTH * y) + x] = color;
}

void clear(uint32_t color) {
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        framebuffer[i] = color;
    }
}

int main() {
    SDL_Window *window;
    SDL_Renderer *renderer;
    SDL_Texture *texture;
    SDL_Event event;

    const double target_framerate = 60.0;
    const double target_frame = 1.0 / target_framerate;

    if (!SDL_Init(SDL_INIT_VIDEO)) {
        fprintf(stderr, "SDL Init failed: %s \n", SDL_GetError());
        return EXIT_FAILURE;
    }

    window = SDL_CreateWindow(
        "CPU Renderer", 
        WIDTH * 4, 
        HEIGHT * 4,
        0
    );

    if (window == NULL) {
        fprintf(stderr, "SDL_CreateWindow failed: %s \n", SDL_GetError());
        SDL_Quit();
        return EXIT_FAILURE;
    }

    renderer = SDL_CreateRenderer(
        window,
        NULL
    );

    if (renderer == NULL) {
        fprintf(stderr, "SDL_CreateRenderer failed: %s \n", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return EXIT_FAILURE;
    }

    texture = SDL_CreateTexture(
        renderer,
        SDL_PIXELFORMAT_XRGB8888,
        SDL_TEXTUREACCESS_STREAMING,
        WIDTH,
        HEIGHT
    );

    if (texture == NULL) {
        fprintf(stderr, "SDL_CreateTexture failed: %s \n", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_DestroyRenderer(renderer);
        SDL_Quit();
        return EXIT_FAILURE;
    }

    SDL_SetTextureScaleMode(texture, SDL_SCALEMODE_NEAREST);

    uint8_t is_running = 1;
    uint32_t frame = 0;

    for (int x = 0; x < FIRE_WIDTH; x++) {
        fire_buffer[(FIRE_HEIGHT - 1) * FIRE_WIDTH + x] = 36;
    }

    while (is_running) {

        uint64_t start = SDL_GetPerformanceCounter();

        // Poll all events
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                is_running = 0;
            }
        }

        clear(0x000000);

        for (int x = 0; x < FIRE_WIDTH; x++) {
            for (int y = 0; y < FIRE_HEIGHT; y++) {
                uint8_t heat = fire_buffer[y * FIRE_WIDTH + x];
                int r = rand() & 3;
                int dst_x = x - r + 1;
                if (dst_x < 0) dst_x = 0;
                if (dst_x >= FIRE_WIDTH) dst_x = FIRE_WIDTH - 1;

                fire_buffer[(y - 1) * FIRE_WIDTH + dst_x] = (heat > 0) ? heat - (r & 1) : 0;
            }
        }
        
        for (int y = 0; y < FIRE_HEIGHT; y++) {
            for (int x = 0; x < FIRE_WIDTH; x++) {
                uint32_t color = fire_palette[fire_buffer[y * FIRE_WIDTH + x]];
                put_pixel(x * 2,     y * 2,     color);
                put_pixel(x * 2 + 1, y * 2,     color);
                put_pixel(x * 2,     y * 2 + 1, color);
                put_pixel(x * 2 + 1, y * 2 + 1, color);
            }
        }
  
        // Copy the contents of the framebuffer to the texture
        SDL_UpdateTexture(
            texture, 
            NULL, 
            framebuffer, 
            WIDTH * sizeof(uint32_t)
        );

        // Display the window and renderer
        SDL_RenderClear(renderer);
        SDL_RenderTexture(renderer, texture, NULL, NULL);
        SDL_RenderPresent(renderer);

        uint64_t end = SDL_GetPerformanceCounter();

        double elapsed = (double)(end - start) / (double)SDL_GetPerformanceFrequency();

        // Cap to target fps
        if (elapsed < target_frame) {
            SDL_Delay((target_frame - elapsed) * 1000);
        }

        frame++;
    }

    SDL_DestroyWindow(window);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyTexture(texture);
    SDL_Quit();

    return EXIT_SUCCESS;
}