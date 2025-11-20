#ifndef LIGHTING_H
#define LIGHTING_H

#include "canvas.h"
#include "math3d.h"

#define MAX_LIGHTS 4

typedef struct {
    vec3_t direction;
} directional_light_t;

void render_lit_wireframe(canvas_t* canvas, vec3_t* vertices, int vertex_count,
                          int edges[][2], int edge_count,
                          mat4_t model, mat4_t view, mat4_t proj,
                          vec3_t light_dir);

// ✅ New function
void render_lit_wireframe_multi(canvas_t* canvas, vec3_t* vertices, int vertex_count,
                                int edges[][2], int edge_count,
                                mat4_t model, mat4_t view, mat4_t proj,
                                directional_light_t* lights, int light_count);

#endif

