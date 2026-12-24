#include <ray3d/arithmetic.h>
#include <vec3d/vec3d.h>
#include <stdbool.h>
#include <immintrin.h>
#include <ray3d/constants.h>

bool ray3d_contains_point(ray3d ray, vec3d point) {
    return ray3d_dist_sq(ray, point) <= EPSILON * EPSILON;
}

void ray3dx8_contains_point(
    const ray3dx8 *restrict ray,
    const vec3dx8 *restrict point,
    uint32_t *restrict ret
) {
    float dist_sq[8];

    ray3dx8_dist_sq(ray, point, dist_sq);

    __m256 dist = _mm256_loadu_ps(dist_sq);
    __m256 epsilon_sq = _mm256_set1_ps(EPSILON * EPSILON);

    __m256 valid = _mm256_cmp_ps(dist, epsilon_sq, _CMP_LE_OQ);

    __m256i result = _mm256_and_si256(
        _mm256_castps_si256(valid),
        _mm256_set1_epi32(1)
    );

    _mm256_storeu_si256((void *)ret, result);
}