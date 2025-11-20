#ifndef MATH3D_H
#define MATH3D_H

#include <stdbool.h>

// --- Vector Types ---
typedef struct {
    float x, y, z;
} vec3_t;

typedef struct {
    float x, y, z, w;
} vec4_t;

// --- Matrix Type ---
typedef struct {
    float m[16];
} mat4_t;

// --- Vector Operations ---
vec3_t vec3_add(vec3_t a, vec3_t b);
vec3_t vec3_sub(vec3_t a, vec3_t b);
vec3_t vec3_scale(vec3_t v, float s);
float vec3_dot(vec3_t a, vec3_t b);
vec3_t vec3_normalize(vec3_t v);
vec3_t vec3_normalize_fast(vec3_t v);
vec3_t vec3_slerp(vec3_t a, vec3_t b, float t);
vec3_t vec3_from_spherical(float radius, float theta, float phi);

// --- Matrix Operations ---
mat4_t mat4_identity();
mat4_t mat4_translate(float x, float y, float z);
mat4_t mat4_scale(float x, float y, float z);
mat4_t mat4_rotate_x(float angle_rad);
mat4_t mat4_rotate_xyz(float angle_x, float angle_y, float angle_z);
mat4_t mat4_perspective(float fov_deg, float aspect, float near, float far);
mat4_t mat4_mul(mat4_t a, mat4_t b);

vec4_t mat4_mul_vec4(mat4_t m, vec4_t v);

#endif // MATH3D_H
