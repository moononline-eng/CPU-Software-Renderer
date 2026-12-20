#include "draw.h"
#include "display.h"
#include <stdlib.h>
#include <math.h>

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
void draw_line(int x0, int y0, int x1, int y1, uint32_t color) {
    int dx = x1 - x0;
    int dy = y1 - y0;

    int steps = abs(dx) > abs(dy) ? abs(dx) : abs(dy);

    if (steps == 0) {
        put_pixel(x0, y0, color);
        return;
    }

    float x_inc = dx / (float)steps;
    float y_inc = dy / (float)steps;

    float x = x0;
    float y = y0;
    for (int i = 0; i <= steps; i++) {
        put_pixel((int)roundf(x), (int)roundf(y), color);
        x += x_inc;
        y += y_inc;
    }
}

void draw_triangle(int x0, int y0, int x1, int y1, int x2, int y2, uint32_t color) {
    draw_line(x0, y0, x1, y1, color);
    draw_line(x1, y1, x2, y2, color);
    draw_line(x2, y2, x0, y0, color);
}

static float edge_function(float ax, float ay, float bx, float by, float px, float py) {
    return (bx - ax) * (py - ay) - (by - ay) * (px - ax);
}

static int min3(int a, int b, int c) { 
    int m = a < b ? a : b; 
    return m < c ? m : c; 
}
static int max3(int a, int b, int c) { 
    int m = a > b ? a : b; 
    return m > c ? m : c; 
}

void draw_filled_triangle(int x0, int y0, int x1, int y1, int x2, int y2, uint32_t color) {
    float area = edge_function(x0, y0, x1, y1, x2, y2);
    if (area == 0) return;  
    if (area < 0) {   // swap corners 1 and 2
        int tx = x1, ty = y1;
        x1 = x2; y1 = y2;
        x2 = tx; y2 = ty;
    }

    // Bounding box
    int min_x = min3(x0, x1, x2);
    int max_x = max3(x0, x1, x2);
    int min_y = min3(y0, y1, y2); 
    int max_y = max3(y0, y1, y2);
    if (min_x < 0) min_x = 0;
    if (min_y < 0) min_y = 0;
    if (max_x > WIDTH - 1)  max_x = WIDTH - 1;
    if (max_y > HEIGHT - 1) max_y = HEIGHT - 1;

    for (int y = min_y; y <= max_y; y++) {
        for (int x = min_x; x <= max_x; x++) {
            float px = x + 0.5f;
            float py = y + 0.5f;

            float w0 = edge_function(x1, y1, x2, y2, px, py);
            float w1 = edge_function(x2, y2, x0, y0, px, py);
            float w2 = edge_function(x0, y0, x1, y1, px, py);

            if (w0 >= 0 && w1 >= 0 && w2 >= 0) {
                put_pixel(x, y, color);
            }
        }
    }
}