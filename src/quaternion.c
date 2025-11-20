#include "../include/quaternion.h"
#include <math.h>

quat_t quat_from_axis_angle(vec3_t axis, float angle_rad) {
    float half = angle_rad * 0.5f;
    float s = sinf(half);
    axis = vec3_normalize_fast(axis);
    return (quat_t){
        .w = cosf(half),
        .x = axis.x * s,
        .y = axis.y * s,
        .z = axis.z * s
    };
}

quat_t quat_mul(quat_t a, quat_t b) {
    return (quat_t){
        .w = a.w*b.w - a.x*b.x - a.y*b.y - a.z*b.z,
        .x = a.w*b.x + a.x*b.w + a.y*b.z - a.z*b.y,
        .y = a.w*b.y - a.x*b.z + a.y*b.w + a.z*b.x,
        .z = a.w*b.z + a.x*b.y - a.y*b.x + a.z*b.w
    };
}

quat_t quat_normalize(quat_t q) {
    float len = sqrtf(q.w*q.w + q.x*q.x + q.y*q.y + q.z*q.z);
    return (quat_t){ q.w/len, q.x/len, q.y/len, q.z/len };
}

mat4_t quat_to_mat4(quat_t q) {
    float xx = q.x*q.x, yy = q.y*q.y, zz = q.z*q.z;
    float xy = q.x*q.y, xz = q.x*q.z, yz = q.y*q.z;
    float wx = q.w*q.x, wy = q.w*q.y, wz = q.w*q.z;

    mat4_t m = mat4_identity();
    m.m[0] = 1.0f - 2.0f*(yy + zz);
    m.m[1] = 2.0f*(xy - wz);
    m.m[2] = 2.0f*(xz + wy);

    m.m[4] = 2.0f*(xy + wz);
    m.m[5] = 1.0f - 2.0f*(xx + zz);
    m.m[6] = 2.0f*(yz - wx);

    m.m[8] = 2.0f*(xz - wy);
    m.m[9] = 2.0f*(yz + wx);
    m.m[10] = 1.0f - 2.0f*(xx + yy);
    return m;
}
