#include <geometry3d/sphere.h>
#include <vec3d/vec3d.h>

#include <immintrin.h>
#include <string.h>

int sphere3d_contains_point(sphere3d sphere, vec3d point) {
    return vec3d_dist_sq(point, sphere.center) <= sphere.radius * sphere.radius;
}

void sphere3dx8_contains_point(
    const sphere3dx8 *restrict sphere,
    const vec3dx8 *restrict point,
    int r[8]
) {
    vec3dx8 delta;
    vec3dx8_sub(point, &sphere->center, &delta);

    __m256 dx = _mm256_loadu_ps(delta.x);
    __m256 dy = _mm256_loadu_ps(delta.y);
    __m256 dz = _mm256_loadu_ps(delta.z);
    __m256 radius = _mm256_loadu_ps(sphere->radius);

    __m256 distance_sq = _mm256_add_ps(
        _mm256_add_ps(
            _mm256_mul_ps(dx, dx),
            _mm256_mul_ps(dy, dy)
        ),
        _mm256_mul_ps(dz, dz)
    );

    __m256 radius_sq = _mm256_mul_ps(radius, radius);

    __m256 contains = _mm256_cmp_ps(
        distance_sq,
        radius_sq,
        _CMP_LE_OQ
    );

    __m256i result = _mm256_and_si256(
        _mm256_castps_si256(contains),
        _mm256_set1_epi32(1)
    );

    memcpy(r, &result, sizeof(result));
}