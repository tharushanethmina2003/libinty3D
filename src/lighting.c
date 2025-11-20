#include "../include/lighting.h"
#include <math.h>

static vec3_t transform_vertex(vec3_t v, mat4_t model, mat4_t view, mat4_t proj,
                               int width, int height, float *brightness_out, vec3_t light_dir)
{
    vec4_t p = {v.x, v.y, v.z, 1.0};
    p = mat4_mul_vec4(model, p);
    vec3_t world = {p.x, p.y, p.z};

    vec3_t normal = vec3_normalize_fast(world);
    light_dir = vec3_normalize_fast(light_dir);

    float brightness = vec3_dot(normal, light_dir);
    if (brightness < 0)
        brightness = 0;
    *brightness_out = brightness;

    p = mat4_mul_vec4(view, p);
    p = mat4_mul_vec4(proj, p);

    if (p.w != 0.0f)
    {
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

void render_lit_wireframe(canvas_t *canvas, vec3_t *vertices, int vertex_count,
                          int edges[][2], int edge_count,
                          mat4_t model, mat4_t view, mat4_t proj, vec3_t light_dir)
{
    for (int i = 0; i < edge_count; i++)
    {
        float b0, b1;
        vec3_t v0 = transform_vertex(vertices[edges[i][0]], model, view, proj, canvas->width, canvas->height, &b0, light_dir);
        vec3_t v1 = transform_vertex(vertices[edges[i][1]], model, view, proj, canvas->width, canvas->height, &b1, light_dir);

        float avg_brightness = (b0 + b1) / 2.0f;
        float final_brightness = avg_brightness * avg_brightness;

        float thickness = 2.5f * final_brightness;
        draw_line_f(canvas, v0.x, v0.y, v1.x, v1.y, thickness);
    }
}

void render_lit_wireframe_multi(canvas_t *canvas, vec3_t *vertices, int vertex_count,
                                int edges[][2], int edge_count, mat4_t model, mat4_t view, mat4_t proj,
                                directional_light_t *lights, int light_count)
{
    for (int i = 0; i < edge_count; i++)
    {
        float b0 = 0, b1 = 0;
        vec4_t p0 = mat4_mul_vec4(model, (vec4_t){vertices[edges[i][0]].x, vertices[edges[i][0]].y, vertices[edges[i][0]].z, 1.0f});
        vec4_t p1 = mat4_mul_vec4(model, (vec4_t){vertices[edges[i][1]].x, vertices[edges[i][1]].y, vertices[edges[i][1]].z, 1.0f});
        vec3_t n0 = vec3_normalize_fast((vec3_t){p0.x, p0.y, p0.z});
        vec3_t n1 = vec3_normalize_fast((vec3_t){p1.x, p1.y, p1.z});

        for (int j = 0; j < light_count; j++)
        {
            vec3_t dir = vec3_normalize_fast(lights[j].direction);
            float dot0 = vec3_dot(n0, dir);
            float dot1 = vec3_dot(n1, dir);
            if (dot0 > 0)
                b0 += dot0;
            if (dot1 > 0)
                b1 += dot1;
        }

        if (b0 > 1)
            b0 = 1;
        if (b1 > 1)
            b1 = 1;

        float temp;
        vec3_t v0 = transform_vertex(vertices[edges[i][0]], model, view, proj, canvas->width, canvas->height, &temp, lights[0].direction);
        vec3_t v1 = transform_vertex(vertices[edges[i][1]], model, view, proj, canvas->width, canvas->height, &temp, lights[0].direction);

        float avg = (b0 + b1) * 0.5f;
        float final = avg * avg;
        draw_line_f(canvas, v0.x, v0.y, v1.x, v1.y, 2.5f * final);
    }
}
