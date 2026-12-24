#include <immintrin.h>
#include <m256/trig.h>

__m256 rt_mm256_cosf_approx(__m256 theta)
{
    const __m256 pi = _mm256_set1_ps(3.14159265358979323846f);
    const __m256 pi2 = _mm256_set1_ps(6.28318530717958647692f);
    const __m256 half_pi = _mm256_set1_ps(1.57079632679489661923f);
    const __m256 three_half_pi = _mm256_set1_ps(4.71238898038468985769f);
    const __m256 one = _mm256_set1_ps(1.0f);
    const __m256 neg_one = _mm256_set1_ps(-1.0f);

    // Reduce theta to [0, 2*pi).
    const __m256 x = _mm256_sub_ps(
        theta,
        _mm256_mul_ps(
            pi2,
            _mm256_floor_ps(_mm256_div_ps(theta, pi2))
        )
    );

    // Reflect into [0, pi/2].
    const __m256 upper = _mm256_cmp_ps(x, half_pi, _CMP_GT_OQ);
    const __m256 lower = _mm256_cmp_ps(x, three_half_pi, _CMP_GT_OQ);

    const __m256 reflected = _mm256_blendv_ps(
        x,
        _mm256_sub_ps(pi, x),
        upper
    );

    const __m256 reduced = _mm256_blendv_ps(
        reflected,
        _mm256_sub_ps(pi2, x),
        lower
    );

    // Cosine is negative between pi/2 and 3*pi/2.
    const __m256 negative = _mm256_and_ps(
        _mm256_cmp_ps(x, half_pi, _CMP_GT_OQ),
        _mm256_cmp_ps(x, three_half_pi, _CMP_LE_OQ)
    );

    const __m256 sign = _mm256_blendv_ps(
        one,
        neg_one,
        negative
    );

    const __m256 x2 = _mm256_mul_ps(reduced, reduced);

    // Taylor polynomial for cos(x).
    __m256 p = _mm256_set1_ps(1.0f / 479001600.0f);  //  1/12!
    p = _mm256_add_ps(
        _mm256_mul_ps(p, x2),
        _mm256_set1_ps(-1.0f / 3628800.0f)           // -1/10!
    );
    p = _mm256_add_ps(
        _mm256_mul_ps(p, x2),
        _mm256_set1_ps(1.0f / 40320.0f)              //  1/8!
    );
    p = _mm256_add_ps(
        _mm256_mul_ps(p, x2),
        _mm256_set1_ps(-1.0f / 720.0f)               // -1/6!
    );
    p = _mm256_add_ps(
        _mm256_mul_ps(p, x2),
        _mm256_set1_ps(1.0f / 24.0f)                 //  1/4!
    );
    p = _mm256_add_ps(
        _mm256_mul_ps(p, x2),
        _mm256_set1_ps(-1.0f / 2.0f)                 // -1/2!
    );
    p = _mm256_add_ps(
        _mm256_mul_ps(p, x2),
        one
    );

    return _mm256_mul_ps(sign, p);
}