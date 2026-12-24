#include <immintrin.h>
#include <m256/trig.h>

__m256 rt_mm256_sinf_approx(__m256 theta)
{
    const __m256 pi = _mm256_set1_ps(3.14159265358979323846f);
    const __m256 pi2 = _mm256_set1_ps(6.28318530717958647692f);
    const __m256 half_pi = _mm256_set1_ps(1.57079632679489661923f);
    const __m256 three_half_pi = _mm256_set1_ps(4.71238898038468985769f);

    // Reduce theta to [0, 2*pi).
    const __m256 x = _mm256_sub_ps(
        theta,
        _mm256_mul_ps(
            pi2,
            _mm256_floor_ps(_mm256_div_ps(theta, pi2))
        )
    );

    // Map to [-pi/2, pi/2].
    const __m256 upper = _mm256_cmp_ps(x, half_pi, _CMP_GT_OQ);
    const __m256 lower = _mm256_cmp_ps(x, three_half_pi, _CMP_GT_OQ);

    __m256 reduced = _mm256_blendv_ps(
        x,
        _mm256_sub_ps(pi, x),
        upper
    );

    reduced = _mm256_blendv_ps(
        reduced,
        _mm256_sub_ps(x, pi2),
        lower
    );

    const __m256 x2 = _mm256_mul_ps(reduced, reduced);

    // Taylor polynomial for sin(x).
    __m256 p = _mm256_set1_ps(-1.0f / 39916800.0f);
    p = _mm256_add_ps(_mm256_mul_ps(p, x2), _mm256_set1_ps(1.0f / 362880.0f));
    p = _mm256_add_ps(_mm256_mul_ps(p, x2), _mm256_set1_ps(-1.0f / 5040.0f));
    p = _mm256_add_ps(_mm256_mul_ps(p, x2), _mm256_set1_ps(1.0f / 120.0f));
    p = _mm256_add_ps(_mm256_mul_ps(p, x2), _mm256_set1_ps(-1.0f / 6.0f));
    p = _mm256_add_ps(_mm256_mul_ps(p, x2), _mm256_set1_ps(1.0f));

    return _mm256_mul_ps(reduced, p);
}
