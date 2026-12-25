#include <geometry3d/sphere.h>
#include <vec3d/vec3d.h>

#include <immintrin.h>

#include <rt2constants.h>

sphere3d sphere3d_from_center_radius(vec3d center, float radius) {
    sphere3d r;

    r.center = center;
    r.radius = radius;

    return r;
}

void sphere3dx8_from_center_radius(
    const vec3dx8 *restrict center,
    const float radius[8],
    sphere3dx8 *restrict r
) {
    r->center = *center;
    _mm256_storeu_ps(r->radius, _mm256_loadu_ps(radius));
}