#ifndef QUATERNION_H
#define QUATERNION_H

#include "math3d.h"

typedef struct {
    float w, x, y, z;
} quat_t;

quat_t quat_from_axis_angle(vec3_t axis, float angle_rad);
quat_t quat_mul(quat_t a, quat_t b);
quat_t quat_normalize(quat_t q);
mat4_t quat_to_mat4(quat_t q);

#endif
