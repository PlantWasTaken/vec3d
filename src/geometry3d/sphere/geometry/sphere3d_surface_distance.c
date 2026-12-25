#include <geometry3d/sphere.h>
#include <vec3d/vec3d.h>

#include <immintrin.h>

#include <rt2constants.h>

float sphere3d_surface_distance(sphere3d sphere, vec3d point) {
    return vec3d_dist(point, sphere.center) - sphere.radius;
}

void sphere3dx8_surface_distance(
    const sphere3dx8 *restrict sphere,
    const vec3dx8 *restrict point,
    float r[8]
) {
    vec3dx8 delta;
    vec3dx8_sub(point, &sphere->center, &delta);

    vec3dx8_dist(&delta, &(vec3dx8){0}, r);

    __m256 distance = _mm256_sub_ps(
        _mm256_loadu_ps(r),
        _mm256_loadu_ps(sphere->radius)
    );

    _mm256_storeu_ps(r, distance);
}