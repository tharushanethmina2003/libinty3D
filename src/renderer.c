#include "../include/renderer.h"

vec3_t project_vertex(vec3_t v, mat4_t model, mat4_t view, mat4_t proj, int width, int height) {
    vec4_t p = {v.x, v.y, v.z, 1.0};
    p = mat4_mul_vec4(model, p);
    p = mat4_mul_vec4(view, p);
    p = mat4_mul_vec4(proj, p);

    if (p.w != 0.0f) {
        p.x /= p.w;
        p.y /= p.w;
        p.z /= p.w;
    }

    vec3_t screen;
    screen.x = (p.x + 1.0f) * 0.5f * width;
    screen.y = (1.0f - p.y) * 0.5f * height;
    screen.z = p.z;
    return screen;
}

void render_wireframe(canvas_t* canvas, vec3_t* vertices, int vertex_count, int edges[][2], int edge_count,
                      mat4_t model, mat4_t view, mat4_t proj) {
    for (int i = 0; i < edge_count; i++) {
        vec3_t v0 = vertices[edges[i][0]];
        vec3_t v1 = vertices[edges[i][1]];

        vec3_t p0 = project_vertex(v0, model, view, proj, canvas->width, canvas->height);
        vec3_t p1 = project_vertex(v1, model, view, proj, canvas->width, canvas->height);

        draw_line_f(canvas, p0.x, p0.y, p1.x, p1.y, 1.0);
    }
}
