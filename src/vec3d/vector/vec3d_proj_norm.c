#include <vec3d/vector.h>

#include <immintrin.h>
#include <math.h>
#include <vec3d/types.h>
#include <vec3d/arithmetic.h>

vec3d vec3d_proj_norm(vec3d a, vec3d b)
{
    float len = sqrtf(vec3d_dot(b, b));
    float zero = (len == 0.0f);

    float inv_len = 1.0f / (len + zero);
    vec3d bh = vec3d_scale(b, inv_len);

    float s = vec3d_dot(a, bh);
    return vec3d_scale(bh, s);
}

void vec3dx8_proj_norm(
    const vec3dx8 *restrict a,
    const vec3dx8 *restrict b,
    vec3dx8 *restrict r
) {
    __m256 ax = _mm256_loadu_ps(a->x);
    __m256 ay = _mm256_loadu_ps(a->y);
    __m256 az = _mm256_loadu_ps(a->z);

    __m256 bx = _mm256_loadu_ps(b->x);
    __m256 by = _mm256_loadu_ps(b->y);
    __m256 bz = _mm256_loadu_ps(b->z);

    __m256 dot = _mm256_add_ps(
        _mm256_add_ps(_mm256_mul_ps(ax, bx), _mm256_mul_ps(ay, by)),
        _mm256_mul_ps(az, bz)
    );

    _mm256_storeu_ps(r->x, _mm256_mul_ps(bx, dot));
    _mm256_storeu_ps(r->y, _mm256_mul_ps(by, dot));
    _mm256_storeu_ps(r->z, _mm256_mul_ps(bz, dot));
}