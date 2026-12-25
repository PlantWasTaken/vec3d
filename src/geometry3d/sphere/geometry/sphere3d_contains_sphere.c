#include <geometry3d/sphere.h>
#include <vec3d/vec3d.h>

#include <immintrin.h>
#include <string.h>

int sphere3d_contains_sphere(sphere3d a, sphere3d b) {
    float radius_difference = a.radius - b.radius;

    return (radius_difference >= 0.0f)
        && (vec3d_dist_sq(a.center, b.center) <= radius_difference * radius_difference);
}

void sphere3dx8_contains_sphere(
    const sphere3dx8 *restrict a,
    const sphere3dx8 *restrict b,
    int r[8]
) {
    __m256 dx = _mm256_sub_ps(
        _mm256_loadu_ps(a->center.x),
        _mm256_loadu_ps(b->center.x)
    );

    __m256 dy = _mm256_sub_ps(
        _mm256_loadu_ps(a->center.y),
        _mm256_loadu_ps(b->center.y)
    );

    __m256 dz = _mm256_sub_ps(
        _mm256_loadu_ps(a->center.z),
        _mm256_loadu_ps(b->center.z)
    );

    __m256 distance_sq = _mm256_add_ps(
        _mm256_add_ps(
            _mm256_mul_ps(dx, dx),
            _mm256_mul_ps(dy, dy)
        ),
        _mm256_mul_ps(dz, dz)
    );

    __m256 radius_difference = _mm256_sub_ps(
        _mm256_loadu_ps(a->radius),
        _mm256_loadu_ps(b->radius)
    );

    __m256 contains = _mm256_and_ps(
        _mm256_cmp_ps(radius_difference, _mm256_setzero_ps(), _CMP_GE_OQ),
        _mm256_cmp_ps(
            distance_sq,
            _mm256_mul_ps(radius_difference, radius_difference),
            _CMP_LE_OQ
        )
    );

    __m256i result = _mm256_and_si256(
        _mm256_castps_si256(contains),
        _mm256_set1_epi32(1)
    );

    memcpy(r, &result, sizeof(result));
}