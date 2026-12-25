#include <immintrin.h>
#include <vec3d/arithmetic.h>

vec3d vec3d_scale(vec3d v, float s) {
    vec3d sv = {s, s, s};
    return vec3d_mul(v, sv);
}

void vec3dx8_scale(
    const vec3dx8 *restrict v,
    const float *restrict s,
    vec3dx8 *restrict r
) {
    const __m256 sv = _mm256_loadu_ps(s);

    _mm256_storeu_ps(r->x,
        _mm256_mul_ps(_mm256_loadu_ps(v->x), sv));

    _mm256_storeu_ps(r->y,
        _mm256_mul_ps(_mm256_loadu_ps(v->y), sv));

    _mm256_storeu_ps(r->z,
        _mm256_mul_ps(_mm256_loadu_ps(v->z), sv));
}