#include <vec3d/generate.h>
#include <math.h>
#include <vec3d/constants.h>

#include <m256/m256.h>
#include <immintrin.h>

//rt_mm256_sinf_approx(theta);
//vert_mm256_cosf_approx(theta);

vec3d vec3d_random_on_sphere(vec3d u)
{
    const float z = 1.0f - 2.0f * u.x;
    const float theta = PI2 * u.y;
    const float radius = sqrtf(1.0f - z * z);

    return (vec3d){
        .x = radius * cosf(theta),
        .y = radius * sinf(theta),
        .z = z
    };
}

void vec3dx8_random_on_sphere(
    const vec3dx8 *restrict u,
    vec3dx8 *restrict r
)
{
    const __m256 one = _mm256_set1_ps(1.0f);
    const __m256 two = _mm256_set1_ps(2.0f);
    const __m256 pi2 = _mm256_set1_ps(PI2);

    const __m256 ux = _mm256_loadu_ps(u->x);
    const __m256 uy = _mm256_loadu_ps(u->y);

    const __m256 z = _mm256_sub_ps(
        one,
        _mm256_mul_ps(two, ux)
    );

    const __m256 theta = _mm256_mul_ps(pi2, uy);

    const __m256 radius = _mm256_sqrt_ps(
        _mm256_sub_ps(
            one,
            _mm256_mul_ps(z, z)
        )
    );

    const __m256 sin_theta = rt_mm256_sinf_approx(theta);
    const __m256 cos_theta = rt_mm256_cosf_approx(theta);

    _mm256_storeu_ps(
        r->x,
        _mm256_mul_ps(radius, cos_theta)
    );

    _mm256_storeu_ps(
        r->y,
        _mm256_mul_ps(radius, sin_theta)
    );

    _mm256_storeu_ps(r->z, z);
}