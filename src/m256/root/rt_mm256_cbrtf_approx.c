#include <immintrin.h>
#include <m256/root.h>

#include <immintrin.h>


#include <immintrin.h>
#include <m256/trig.h>


__m256 rt_mm256_cbrtf_approx(__m256 x)
{
    const __m256 zero = _mm256_setzero_ps();
    const __m256 one  = _mm256_set1_ps(1.0f);
    const __m256 two  = _mm256_set1_ps(2.0f);

    const __m256 sign = _mm256_and_ps(
        x, _mm256_set1_ps(-0.0f)
    );

    const __m256 abs_x = _mm256_andnot_ps(
        _mm256_set1_ps(-0.0f), x
    );

    const __m256 is_zero = _mm256_cmp_ps(
        abs_x, zero, _CMP_EQ_OQ
    );

    const __m256 safe_x = _mm256_blendv_ps(
        abs_x, one, is_zero
    );

    // Initial estimate.
    const __m256i bits = _mm256_castps_si256(safe_x);
    const __m256i exponent = _mm256_srli_epi32(bits, 23);
    const __m256i initial_exp = _mm256_add_epi32(
        _mm256_srli_epi32(exponent, 1),
        _mm256_set1_epi32(63)
    );

    __m256 y = _mm256_castsi256_ps(
        _mm256_slli_epi32(initial_exp, 23)
    );

    // Halley's method.
    for (int i = 0; i < 10; ++i)
    {
        const __m256 y2 = _mm256_mul_ps(y, y);
        const __m256 y3 = _mm256_mul_ps(y2, y);

        const __m256 numerator = _mm256_add_ps(
            y3, _mm256_mul_ps(two, safe_x)
        );

        const __m256 denominator = _mm256_add_ps(
            _mm256_mul_ps(two, y3), safe_x
        );

        y = _mm256_mul_ps(
            y, _mm256_div_ps(numerator, denominator)
        );
    }

    y = _mm256_xor_ps(y, sign);

    return _mm256_blendv_ps(y, zero, is_zero);
}