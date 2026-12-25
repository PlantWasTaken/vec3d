#include <geometry3d/plane.h>

#include <math.h>
#include <immintrin.h>
#include <string.h>

#include <rt2constants.h>

int plane3d_contains_point(plane3d plane, vec3d point) {
    return fabsf(plane3d_signed_distance(plane, point)) <= EPSILON;
}

void plane3dx8_contains_point(
    const plane3dx8 *restrict plane,
    const vec3dx8 *restrict point,
    int *restrict r
) {
    float distance[8];
    plane3dx8_signed_distance(plane, point, distance);

    __m256 abs_distance = _mm256_andnot_ps(
        _mm256_set1_ps(-0.0f),
        _mm256_loadu_ps(distance)
    );

    __m256 contains = _mm256_cmp_ps(
        abs_distance,
        _mm256_set1_ps(EPSILON),
        _CMP_LE_OQ
    );

    __m256i result = _mm256_and_si256(
        _mm256_castps_si256(contains),
        _mm256_set1_epi32(1)
    );

    memcpy(r, &result, sizeof(result));
}