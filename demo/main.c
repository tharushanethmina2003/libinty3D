#include <stdio.h>
#include <math.h>
#include "../include/animation.h"
#include "../include/canvas.h"
#include "../include/math3d.h"
#include "../include/renderer.h"
#include "../include/quaternion.h"
#include "../include/mesh.h"
#include "../include/lighting.h"

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

void draw_clock_face()
{
    const int canvas_size = 300;
    const float cx = canvas_size / 2.0f;
    const float cy = canvas_size / 2.0f;
    const float radius = 140.0f;

    canvas_t *canvas = create_canvas(canvas_size, canvas_size);

    for (int angle_deg = 0; angle_deg < 360; angle_deg += 15)
    {
        float rad = angle_deg * M_PI / 180.0f;
        float x = cx + radius * cosf(rad);
        float y = cy + radius * sinf(rad);
        draw_line_f(canvas, cx, cy, x, y, 1.0f);
    }

    save_canvas_as_pgm(canvas, "build/clock_face.pgm");
    free_canvas(canvas);
}

void draw_cube()
{
    vec3_t cube_vertices[] = {
        {-1, -1, -1}, {1, -1, -1}, {1, 1, -1}, {-1, 1, -1}, {-1, -1, 1}, {1, -1, 1}, {1, 1, 1}, {-1, 1, 1}};

    int cube_edges[][2] = {
        {0, 1}, {1, 2}, {2, 3}, {3, 0}, {4, 5}, {5, 6}, {6, 7}, {7, 4}, {0, 4}, {1, 5}, {2, 6}, {3, 7}};

    int width = 500, height = 500;
    mat4_t view = mat4_translate(0, 0, -6);
    mat4_t proj = mat4_perspective(60.0f, (float)width / height, 0.1f, 100.0f);

    for (int frame = 0; frame < 60; frame++)
    {
        canvas_t *canvas = create_canvas(width, height);

        float angle = frame * 0.1f;
        mat4_t scale = mat4_scale(0.5f, 0.5f, 0.5f);
        mat4_t rotation = mat4_rotate_xyz(angle, angle, 0);
        mat4_t model = mat4_mul(scale, rotation);

        render_wireframe(canvas, cube_vertices, 8, cube_edges, 12, model, view, proj);

        char filename[64];
        sprintf(filename, "build/cube/cube%03d.pgm", frame);
        save_canvas_as_pgm(canvas, filename);
        free_canvas(canvas);
    }
}

void draw_rotating_soccer_ball()
{
    int width = 500, height = 500;

    mat4_t camera_tilt = mat4_rotate_x(-0.4f);
    mat4_t camera_move = mat4_translate(0, 0, -6);
    mat4_t view = mat4_mul(camera_tilt, camera_move);
    mat4_t proj = mat4_perspective(60.0f, (float)width / height, 0.1f, 100.0f);

    for (int frame = 0; frame < 60; frame++)
    {
        canvas_t *canvas = create_canvas(width, height);

        float angle = frame * 0.1f;
        vec3_t axis = {1.0f, 1.0f, 0.0f};
        quat_t q = quat_from_axis_angle(axis, angle);
        mat4_t rotation = quat_to_mat4(q);
        mat4_t scale = mat4_scale(0.5f, 0.5f, 0.5f);
        mat4_t model = mat4_mul(scale, rotation);

        render_wireframe(canvas,
                         soccer_ball_vertices, soccer_ball_vertex_count,
                         soccer_ball_edges, soccer_ball_edge_count,
                         model, view, proj);

        char filename[64];
        sprintf(filename, "build/soccer_ball/soccer_%03d.pgm", frame);
        save_canvas_as_pgm(canvas, filename);
        free_canvas(canvas);
    }
}

void render_rotating_soccer_ball_with_lighting()
{
    int width = 500, height = 500;

    mat4_t camera_tilt = mat4_rotate_x(-0.4f);
    mat4_t camera_move = mat4_translate(0, 0, -6);
    mat4_t view = mat4_mul(camera_tilt, camera_move);
    mat4_t proj = mat4_perspective(60.0f, (float)width / height, 0.1f, 100.0f);

    for (int frame = 0; frame < 60; frame++)
    {
        canvas_t *canvas = create_canvas(width, height);

        float angle = frame * 0.1f;
        vec3_t axis = {1.0f, 1.0f, 0.0f};
        quat_t q = quat_from_axis_angle(axis, angle);
        mat4_t rotation = quat_to_mat4(q);
        mat4_t scale = mat4_scale(0.5f, 0.5f, 0.5f);
        mat4_t model = mat4_mul(scale, rotation);

        directional_light_t lights[] = {
            {.direction = {-2.0f, 3.0f, 2.0f}},
            {.direction = {2.0f, -1.5f, 1.0f}}};

        render_lit_wireframe_multi(canvas,
                                   soccer_ball_vertices, soccer_ball_vertex_count,
                                   soccer_ball_edges, soccer_ball_edge_count,
                                   model, view, proj,
                                   lights, 2);

        char filename[64];
        sprintf(filename, "build/soccer_ball_lighting/soccer_%03d.pgm", frame);
        save_canvas_as_pgm(canvas, filename);
        free_canvas(canvas);
    }
}

int main()
{
    printf("Drawing clock face...\n");
    draw_clock_face();

    printf("Drawing cube...\n");
    draw_cube();

    printf("Rendering soccer ball animation...\n");
    draw_rotating_soccer_ball();

    printf("Rendering soccer ball animation with multiple lighting...\n");
    render_rotating_soccer_ball_with_lighting();

    printf("Rendering solar system animation...\n");
    render_solar_system_animation();

    printf("Done.\n");
    return 0;
}
