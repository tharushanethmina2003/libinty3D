#ifndef RENDERER_H
#define RENDERER_H

#include "canvas.h"
#include "math3d.h"

vec3_t project_vertex(vec3_t v, mat4_t model, mat4_t view, mat4_t proj, int width, int height);
void render_wireframe(canvas_t* canvas, vec3_t* vertices, int vertex_count, int edges[][2], int edge_count,
                      mat4_t model, mat4_t view, mat4_t proj);

#endif
