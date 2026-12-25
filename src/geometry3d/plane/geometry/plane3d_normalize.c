#include <geometry3d/plane.h>
#include <vec3d/vec3d.h>

#include <immintrin.h>

#include <rt2constants.h>

plane3d plane3d_normalize(plane3d plane) {
    plane.normal = vec3d_normalize(plane.normal);
    return plane;
}

void plane3dx8_normalize(
    const plane3dx8 *restrict plane,
    plane3dx8 *restrict r
) {
    r->point = plane->point;
    vec3dx8_normalize(&plane->normal, &r->normal);
}