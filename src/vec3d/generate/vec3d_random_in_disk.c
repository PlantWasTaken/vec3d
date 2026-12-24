#include <vec3d/generate.h>
#include <math.h>
#include <vec3d/constants.h>

#include <m256/m256.h>
#include <immintrin.h>

vec3d vec3d_random_in_disk(vec3d u)
{
    const float radius = sqrtf(u.x);
    const float theta = PI2 * u.y;

    return (vec3d){
        .x = radius * cosf(theta),
        .y = radius * sinf(theta),
        .z = 0.0f
    };
}

void vec3dx8_random_in_disk(
    const vec3dx8 *restrict u,
    vec3dx8 *restrict r
)
{
    const __m256 ux = _mm256_loadu_ps(u->x);
    const __m256 uy = _mm256_loadu_ps(u->y);

    const __m256 radius = _mm256_sqrt_ps(ux);
    const __m256 theta = _mm256_mul_ps(
        _mm256_set1_ps(PI2),
        uy
    );

    const __m256 x = _mm256_mul_ps(
        radius,
        rt_mm256_cosf_approx(theta)
    );

    const __m256 y = _mm256_mul_ps(
        radius,
        rt_mm256_sinf_approx(theta)
    );

    _mm256_storeu_ps(r->x, x);
    _mm256_storeu_ps(r->y, y);
    _mm256_storeu_ps(r->z, _mm256_setzero_ps());
}