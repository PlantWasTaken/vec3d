#include <geometry3d/plane.h>
#include <vec3d/vec3d.h>

#include <immintrin.h>
#include <stdio.h>
#include <rt2constants.h>

float plane3d_signed_distance(plane3d plane, vec3d point) {
    return vec3d_dot(
        vec3d_sub(point, plane.point),
        plane.normal
    );
}

void plane3dx8_signed_distance(
    const plane3dx8 *restrict plane,
    const vec3dx8 *restrict point,
    float *restrict r
) {
    vec3dx8 delta;
    vec3dx8_sub(point, &plane->point, &delta);
    vec3dx8_dot(&delta, &plane->normal, r);
}