#include <vec3d/vector.h>

#include <immintrin.h>
#include <math.h>

#include <vec3d/arithmetic.h>
#include <vec3d/comp.h>
#include <vec3d/types.h>

vec3d vec3d_lerp_clamped(vec3d a, vec3d b, float t) {
    t = clamp(t);

    vec3d v = vec3d_sub(b, a);
    v = vec3d_scale(v, t);
    v = vec3d_add(a, v);

    return v;
}

void vec3dx8_lerp_clamped(
    const vec3dx8 *restrict a,
    const vec3dx8 *restrict b,
    const float *restrict t,
    vec3dx8 *restrict r
) {
    __m256 tv = _mm256_loadu_ps(t);
    tv = _mm256_max_ps(_mm256_setzero_ps(), tv);
    tv = _mm256_min_ps(_mm256_set1_ps(1.0f), tv);

    const __m256 ax = _mm256_loadu_ps(a->x);
    const __m256 ay = _mm256_loadu_ps(a->y);
    const __m256 az = _mm256_loadu_ps(a->z);

    _mm256_storeu_ps(r->x,
        _mm256_add_ps(ax, _mm256_mul_ps(
            _mm256_sub_ps(_mm256_loadu_ps(b->x), ax), tv)));

    _mm256_storeu_ps(r->y,
        _mm256_add_ps(ay, _mm256_mul_ps(
            _mm256_sub_ps(_mm256_loadu_ps(b->y), ay), tv)));

    _mm256_storeu_ps(r->z,
        _mm256_add_ps(az, _mm256_mul_ps(
            _mm256_sub_ps(_mm256_loadu_ps(b->z), az), tv)));
}