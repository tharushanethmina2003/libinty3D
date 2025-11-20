#include <math.h>
#include "../include/math3d.h"

// --- Vector Operations ---
vec3_t vec3_add(vec3_t a, vec3_t b) {
    return (vec3_t){ a.x + b.x, a.y + b.y, a.z + b.z };
}

vec3_t vec3_sub(vec3_t a, vec3_t b) {
    return (vec3_t){ a.x - b.x, a.y - b.y, a.z - b.z };
}

vec3_t vec3_scale(vec3_t v, float s) {
    return (vec3_t){ v.x * s, v.y * s, v.z * s };
}

float vec3_dot(vec3_t a, vec3_t b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

vec3_t vec3_normalize(vec3_t v) {
    float len = sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
    if (len == 0) return (vec3_t){ 0, 0, 0 };
    return (vec3_t){ v.x / len, v.y / len, v.z / len };
}

vec3_t vec3_normalize_fast(vec3_t v) {
    float len = sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
    return len > 0 ? (vec3_t){ v.x / len, v.y / len, v.z / len } : v;
}

vec3_t vec3_slerp(vec3_t a, vec3_t b, float t) {
    a = vec3_normalize(a);
    b = vec3_normalize(b);

    float dot = vec3_dot(a, b);
    if (dot > 1.0f) dot = 1.0f;
    if (dot < -1.0f) dot = -1.0f;

    float theta = acosf(dot);
    if (theta < 1e-5f) {
        // LERP fallback
        vec3_t result = {
            a.x + t * (b.x - a.x),
            a.y + t * (b.y - a.y),
            a.z + t * (b.z - a.z)
        };
        return vec3_normalize(result);
    }

    float sin_theta = sinf(theta);
    float scale_a = sinf((1 - t) * theta) / sin_theta;
    float scale_b = sinf(t * theta) / sin_theta;

    return (vec3_t){
        scale_a * a.x + scale_b * b.x,
        scale_a * a.y + scale_b * b.y,
        scale_a * a.z + scale_b * b.z
    };
}

vec3_t vec3_from_spherical(float radius, float theta, float phi) {
    return (vec3_t){
        radius * sinf(theta) * cosf(phi),
        radius * sinf(theta) * sinf(phi),
        radius * cosf(theta)
    };
}

// --- Matrix Operations ---
mat4_t mat4_identity() {
    mat4_t m = { 0 };
    m.m[0] = m.m[5] = m.m[10] = m.m[15] = 1.0f;
    return m;
}

mat4_t mat4_translate(float x, float y, float z) {
    mat4_t m = mat4_identity();
    m.m[12] = x;
    m.m[13] = y;
    m.m[14] = z;
    return m;
}

mat4_t mat4_scale(float x, float y, float z) {
    mat4_t m = mat4_identity();
    m.m[0] = x;
    m.m[5] = y;
    m.m[10] = z;
    return m;
}

mat4_t mat4_rotate_x(float angle_rad) {
    mat4_t m = mat4_identity();
    float c = cosf(angle_rad);
    float s = sinf(angle_rad);
    m.m[5] = c;
    m.m[6] = -s;
    m.m[9] = s;
    m.m[10] = c;
    return m;
}

mat4_t mat4_rotate_xyz(float angle_x, float angle_y, float angle_z) {
    float cx = cosf(angle_x), sx = sinf(angle_x);
    float cy = cosf(angle_y), sy = sinf(angle_y);
    float cz = cosf(angle_z), sz = sinf(angle_z);

    mat4_t rx = mat4_identity();
    rx.m[5] = cx; rx.m[6] = -sx;
    rx.m[9] = sx; rx.m[10] = cx;

    mat4_t ry = mat4_identity();
    ry.m[0] = cy; ry.m[2] = sy;
    ry.m[8] = -sy; ry.m[10] = cy;

    mat4_t rz = mat4_identity();
    rz.m[0] = cz; rz.m[1] = -sz;
    rz.m[4] = sz; rz.m[5] = cz;

    return mat4_mul(rz, mat4_mul(ry, rx));
}

mat4_t mat4_perspective(float fov_deg, float aspect, float near, float far) {
    float fov_rad = fov_deg * (3.14159f / 180.0f);
    float f = 1.0f / tanf(fov_rad / 2.0f);
    mat4_t m = { 0 };
    m.m[0] = f / aspect;
    m.m[5] = f;
    m.m[10] = (far + near) / (near - far);
    m.m[11] = -1.0f;
    m.m[14] = (2.0f * far * near) / (near - far);
    return m;
}

mat4_t mat4_mul(mat4_t a, mat4_t b) {
    mat4_t r = {0};
    for (int row = 0; row < 4; ++row) {
        for (int col = 0; col < 4; ++col) {
            for (int k = 0; k < 4; ++k) {
                r.m[col + row * 4] += a.m[k + row * 4] * b.m[col + k * 4];
            }
        }
    }
    return r;
}

vec4_t mat4_mul_vec4(mat4_t m, vec4_t v) {
    vec4_t r;
    r.x = m.m[0]*v.x + m.m[4]*v.y + m.m[8]*v.z + m.m[12]*v.w;
    r.y = m.m[1]*v.x + m.m[5]*v.y + m.m[9]*v.z + m.m[13]*v.w;
    r.z = m.m[2]*v.x + m.m[6]*v.y + m.m[10]*v.z + m.m[14]*v.w;
    r.w = m.m[3]*v.x + m.m[7]*v.y + m.m[11]*v.z + m.m[15]*v.w;
    return r;
}
