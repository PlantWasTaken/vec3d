#include <geometry3d/plane.h>
#include <vec3d/vec3d.h>

#include <immintrin.h>

#include <rt2constants.h>

plane3d plane3d_flip(plane3d plane) {
    plane.normal = vec3d_neg(plane.normal);
    return plane;
}

void plane3dx8_flip(
    const plane3dx8 *restrict plane,
    plane3dx8 *restrict r
) {
    r->point = plane->point;
    vec3dx8_neg(&plane->normal, &r->normal);
}