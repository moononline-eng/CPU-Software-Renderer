#pragma once
#include <stdint.h>
#include <stdbool.h>

#define WIDTH 1920
#define HEIGHT 1080

extern uint32_t framebuffer[WIDTH * HEIGHT];

bool display_init(const char *title, int scale);
void display_present(void);
void display_set_title(const char *title);
void display_shutdown(void);
