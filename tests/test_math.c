#include <stdio.h>
#include "../include/math3d.h"

int main() {
    vec3_t v = vec3_from_spherical(1.0, 0.0, 3.1415/2);
    printf("From Spherical: x=%.2f y=%.2f z=%.2f\n", v.x, v.y, v.z);

    vec3_t norm = vec3_normalize_fast(v);
    printf("Normalized: x=%.2f y=%.2f z=%.2f\n", norm.x, norm.y, norm.z);

    mat4_t m = mat4_translate(1.0, 2.0, 3.0);
    printf("Translate matrix:\n");
    for (int i = 0; i < 4; i++) {
        printf("%.2f %.2f %.2f %.2f\n", m.m[i], m.m[i+4], m.m[i+8], m.m[i+12]);
    }

    return 0;
}
