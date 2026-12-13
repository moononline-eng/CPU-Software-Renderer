#pragma once
#include <stdint.h>
#include <stdbool.h>

#define WIDTH 320
#define HEIGHT 200

extern uint32_t framebuffer[WIDTH * HEIGHT];

bool display_init(const char *title, int scale);
void display_present(void);
void display_shutdown(void);
