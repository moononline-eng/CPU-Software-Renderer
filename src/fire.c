#include <stdlib.h>
#include <stdint.h>
#include "fire.h"
#include "draw.h"
#include "display.h"

#define FIRE_WIDTH  (WIDTH / 2)
#define FIRE_HEIGHT (HEIGHT / 2)

static uint8_t fire_buffer[FIRE_WIDTH * FIRE_HEIGHT];

static const uint32_t fire_palette[37] = {
    0x070707, 0x1F0707, 0x2F0F07, 0x470F07, 0x571707, 0x671F07,
    0x771F07, 0x8F2707, 0x9F2F07, 0xAF3F07, 0xBF4707, 0xC74707,
    0xDF4F07, 0xDF5707, 0xDF5707, 0xD75F07, 0xD75F07, 0xD7670F,
    0xCF6F0F, 0xCF770F, 0xCF7F0F, 0xCF8717, 0xC78717, 0xC78F17,
    0xC7971F, 0xBF9F1F, 0xBF9F1F, 0xBFA727, 0xBFA727, 0xBFAF2F,
    0xB7AF2F, 0xB7B72F, 0xB7B737, 0xCFCF6F, 0xDFDF9F, 0xEFEFC7,
    0xFFFFFF
};

void fire_init(void) {
    for (int x = 0; x < FIRE_WIDTH; x++) {
        fire_buffer[(FIRE_HEIGHT - 1) * FIRE_WIDTH + x] = 36;
    }
}

void fire_update(void) {
    for (int x = 0; x < FIRE_WIDTH; x++) {
        // Start at y = 1: each cell writes to the row above it
        for (int y = 1; y < FIRE_HEIGHT; y++) {
            uint8_t heat = fire_buffer[y * FIRE_WIDTH + x];
            int r = rand() & 3;
            int dst_x = x - r + 1;
            if (dst_x < 0) dst_x = 0;
            if (dst_x >= FIRE_WIDTH) dst_x = FIRE_WIDTH - 1;

            fire_buffer[(y - 1) * FIRE_WIDTH + dst_x] = (heat > 0) ? heat - (r & 1) : 0;
        }
    }
}

void fire_draw(void) {
    for (int y = 0; y < FIRE_HEIGHT; y++) {
        for (int x = 0; x < FIRE_WIDTH; x++) {
            uint32_t color = fire_palette[fire_buffer[y * FIRE_WIDTH + x]];
            put_pixel(x * 2,     y * 2,     color);
            put_pixel(x * 2 + 1, y * 2,     color);
            put_pixel(x * 2,     y * 2 + 1, color);
            put_pixel(x * 2 + 1, y * 2 + 1, color);
        }
    }
}
