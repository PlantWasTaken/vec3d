#include <vec3d/vector.h>

#include <immintrin.h>
#include <vec3d/types.h>
#include <vec3d/arithmetic.h>

vec3d vec3d_proj(vec3d a, vec3d b) {
    float ab = vec3d_dot(a, b);
    float bb = vec3d_dot(b, b);

    //div by 0
    float s = (float)(bb == 0.0f);
    float sc = ab / (bb + s);

    return vec3d_scale(b, sc);
}

void vec3dx8_proj(
    const vec3dx8* restrict a,
    const vec3dx8* restrict b,
    vec3dx8* restrict r
) {
    __m256 ax = _mm256_loadu_ps(a->x);
    __m256 ay = _mm256_loadu_ps(a->y);
    __m256 az = _mm256_loadu_ps(a->z);

    __m256 bx = _mm256_loadu_ps(b->x);
    __m256 by = _mm256_loadu_ps(b->y);
    __m256 bz = _mm256_loadu_ps(b->z);

    __m256 ab = _mm256_add_ps(
        _mm256_add_ps(_mm256_mul_ps(ax, bx), _mm256_mul_ps(ay, by)),
        _mm256_mul_ps(az, bz)
    );

    __m256 bb = _mm256_add_ps(
        _mm256_add_ps(_mm256_mul_ps(bx, bx), _mm256_mul_ps(by, by)),
        _mm256_mul_ps(bz, bz)
    );

    __m256 zero = _mm256_setzero_ps();
    __m256 mask = _mm256_cmp_ps(bb, zero, _CMP_EQ_OQ);

    bb = _mm256_blendv_ps(bb, _mm256_set1_ps(1.0f), mask);

    __m256 sc = _mm256_div_ps(ab, bb);

    _mm256_storeu_ps(r->x, _mm256_mul_ps(bx, sc));
    _mm256_storeu_ps(r->y, _mm256_mul_ps(by, sc));
    _mm256_storeu_ps(r->z, _mm256_mul_ps(bz, sc));
}