// canvas.c
#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include "canvas.h"

canvas_t* create_canvas(int width, int height) {
    canvas_t* c = malloc(sizeof(canvas_t));
    c->width = width;
    c->height = height;

    c->pixels = malloc(height * sizeof(float*));
    for (int i = 0; i < height; i++) {
        c->pixels[i] = calloc(width, sizeof(float));
    }

    return c;
}

void free_canvas(canvas_t* c) {
    for (int i = 0; i < c->height; i++) {
        free(c->pixels[i]);
    }
    free(c->pixels);
    free(c);
}

void set_pixel_f(canvas_t* c, float x, float y, float intensity) {
    int ix = (int)x;
    int iy = (int)y;

    if (ix >= 0 && ix < c->width && iy >= 0 && iy < c->height) {
        c->pixels[iy][ix] = fminf(1.0, fmaxf(0.0, intensity));
    }
}

void draw_line_f(canvas_t* c, float x0, float y0, float x1, float y1, float thickness) {
    float dx = x1 - x0;
    float dy = y1 - y0;
    float steps = fmaxf(fabsf(dx), fabsf(dy));

    for (int i = 0; i <= steps; i++) {
        float t = i / steps;
        float x = x0 + t * dx;
        float y = y0 + t * dy;
        for (float tx = -thickness/2; tx <= thickness/2; tx += 1.0) {
            for (float ty = -thickness/2; ty <= thickness/2; ty += 1.0) {
                set_pixel_f(c, x + tx, y + ty, 1.0);
            }
        }
    }
}

void save_canvas_as_pgm(canvas_t* c, const char* filename) {
    FILE* f = fopen(filename, "w");
    fprintf(f, "P2\n%d %d\n255\n", c->width, c->height);
    for (int i = 0; i < c->height; i++) {
        for (int j = 0; j < c->width; j++) {
            fprintf(f, "%d ", (int)(c->pixels[i][j] * 255));
        }
        fprintf(f, "\n");
    }
    fclose(f);
}
