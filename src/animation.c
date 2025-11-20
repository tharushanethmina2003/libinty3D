#include "../include/mesh.h"
#include "../include/canvas.h"
#include "../include/lighting.h"
#include "../include/math3d.h"
#include "../include/quaternion.h"
#include <stdio.h>
#include <math.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// Cubic Bézier interpolation between 4 points
vec3_t bezier_cubic(vec3_t p0, vec3_t p1, vec3_t p2, vec3_t p3, float t) {
    float u = 1.0f - t;
    float tt = t * t;
    float uu = u * u;
    float uuu = uu * u;
    float ttt = tt * t;

    vec3_t result = vec3_scale(p0, uuu);
    result = vec3_add(result, vec3_scale(p1, 3 * uu * t));
    result = vec3_add(result, vec3_scale(p2, 3 * u * tt));
    result = vec3_add(result, vec3_scale(p3, ttt));
    return result;
}

void render_solar_system_animation() {
    int width = 500, height = 500;

    mat4_t camera_tilt = mat4_rotate_x(-0.5f);
    mat4_t camera_move = mat4_translate(0, -1, -14);
    mat4_t view = mat4_mul(camera_tilt, camera_move);
    mat4_t proj = mat4_perspective(60.0f, (float)width / height, 0.1f, 100.0f);

    vec3_t sun_position = {0.0f, 0.0f, 0.0f};
    int total_frames = 240;

    float start_angles[] = { 0.0f, M_PI / 3.0f, M_PI / 1.5f };
    float orbit_radii[]  = { 5.0f, 8.0f, 11.0f };
    float sizes[]        = { 0.5f, 0.6f, 0.45f };

    for (int frame = 0; frame < total_frames; frame++) {
        canvas_t* canvas = create_canvas(width, height);
        float t = (float)frame / total_frames;
        float angle_t = t * 2.0f * M_PI;

        // === SUN ===
        mat4_t sun_model = mat4_scale(0.6f, 0.6f, 0.6f);
        vec3_t dummy_light = {0, 1, 0}; // unused
        render_lit_wireframe(canvas,
            soccer_ball_vertices, soccer_ball_vertex_count,
            soccer_ball_edges, soccer_ball_edge_count,
            sun_model, view, proj, dummy_light);

        // === PLANETS ===
        for (int i = 0; i < 3; i++) {
            float orbit_angle = fmodf(start_angles[i] + angle_t, 2.0f * M_PI);
            float x = cosf(orbit_angle) * orbit_radii[i];
            float z = sinf(orbit_angle) * orbit_radii[i];

            vec3_t planet_pos = {x, 0, z};
            vec3_t light_dir = vec3_normalize(vec3_sub(sun_position, planet_pos));

            quat_t spin = quat_from_axis_angle((vec3_t){0, 1, 0}, angle_t);
            mat4_t rotation = quat_to_mat4(spin);
            mat4_t scale = mat4_scale(sizes[i], sizes[i], sizes[i]);
            mat4_t translate = mat4_translate(x, 0, z);
            mat4_t model = mat4_mul(translate, mat4_mul(scale, rotation));

            render_lit_wireframe(canvas,
                soccer_ball_vertices, soccer_ball_vertex_count,
                soccer_ball_edges, soccer_ball_edge_count,
                model, view, proj, light_dir);
        }

        // === CUBIC BÉZIER COMET (PING-PONG LOOP) ===
        vec3_t p0 = { -12, 1, -8 };
        vec3_t p1 = { -4, 4, 0 };
        vec3_t p2 = { 4, -2, 0 };
        vec3_t p3 = { 12, 1, 8 };

        float t_loop = (float)frame / total_frames;
        float t_bezier = t_loop <= 0.5f ? 2.0f * t_loop : 2.0f * (1.0f - t_loop);
        vec3_t bez_pos = bezier_cubic(p0, p1, p2, p3, t_bezier);
        vec3_t bez_light = vec3_normalize(vec3_sub(sun_position, bez_pos));

        quat_t bez_spin = quat_from_axis_angle((vec3_t){0, 1, 0}, angle_t);
        mat4_t bez_rotation = quat_to_mat4(bez_spin);
        mat4_t bez_scale = mat4_scale(0.25f, 0.25f, 0.25f);
        mat4_t bez_translate = mat4_translate(bez_pos.x, bez_pos.y, bez_pos.z);
        mat4_t bez_model = mat4_mul(bez_translate, mat4_mul(bez_scale, bez_rotation));

        render_lit_wireframe(canvas,
            soccer_ball_vertices, soccer_ball_vertex_count,
            soccer_ball_edges, soccer_ball_edge_count,
            bez_model, view, proj, bez_light);

        // === OUTPUT FRAME ===
        char filename[64];
        sprintf(filename, "build/solar_system/solar_%03d.pgm", frame);
        save_canvas_as_pgm(canvas, filename);
        free_canvas(canvas);
    }
}
