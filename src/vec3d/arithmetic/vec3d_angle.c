#include <immintrin.h>
#include <math.h>
#include <vec3d/arithmetic.h>
#include <vec3d/vector.h>
#include <rt2constants.h>

float vec3d_angle(vec3d a, vec3d b)
{
    const float len_a = vec3d_length(a);
    const float len_b = vec3d_length(b);

    const float denominator = len_a * len_b;
    const float valid = (float)(denominator > 0.0f);

    const float safe_denominator = denominator + (1.0f - valid);

    const float cosine = vec3d_dot(a, b) / safe_denominator;
    const float clamped = fmaxf(-1.0f, fminf(1.0f, cosine));

    return acosf(clamped) * valid;
}
void vec3dx8_angle(
    const vec3dx8 *restrict a,
    const vec3dx8 *restrict b,
    float *restrict r
)
{
    const __m256 ax = _mm256_loadu_ps(a->x);
    const __m256 ay = _mm256_loadu_ps(a->y);
    const __m256 az = _mm256_loadu_ps(a->z);

    const __m256 bx = _mm256_loadu_ps(b->x);
    const __m256 by = _mm256_loadu_ps(b->y);
    const __m256 bz = _mm256_loadu_ps(b->z);

    const __m256 dot = _mm256_add_ps(
        _mm256_add_ps(
            _mm256_mul_ps(ax, bx),
            _mm256_mul_ps(ay, by)
        ),
        _mm256_mul_ps(az, bz)
    );

    const __m256 len_a_sq = _mm256_add_ps(
        _mm256_add_ps(_mm256_mul_ps(ax, ax), _mm256_mul_ps(ay, ay)),
        _mm256_mul_ps(az, az)
    );

    const __m256 len_b_sq = _mm256_add_ps(
        _mm256_add_ps(_mm256_mul_ps(bx, bx), _mm256_mul_ps(by, by)),
        _mm256_mul_ps(bz, bz)
    );

    const __m256 denominator = _mm256_sqrt_ps(
        _mm256_mul_ps(len_a_sq, len_b_sq)
    );

    const __m256 zero = _mm256_setzero_ps();

    const __m256 valid = _mm256_cmp_ps(
        denominator, zero, _CMP_GT_OQ
    );

    const __m256 safe_denominator = _mm256_blendv_ps(
        _mm256_set1_ps(1.0f), denominator, valid
    );

    const __m256 cosine = _mm256_max_ps(
        _mm256_set1_ps(-1.0f),
        _mm256_min_ps(
            _mm256_set1_ps(1.0f),
            _mm256_div_ps(dot, safe_denominator)
        )
    );

    // Higher-accuracy acos approximation.
    const __m256 abs_cos = _mm256_andnot_ps(
        _mm256_set1_ps(-0.0f), cosine
    );

    const __m256 t = _mm256_sub_ps(
        _mm256_set1_ps(1.0f), abs_cos
    );

    __m256 p = _mm256_set1_ps(0.00222793267486f);
    p = _mm256_add_ps(
        _mm256_mul_ps(p, t),
        _mm256_set1_ps(-0.00246735764026f)
    );
    p = _mm256_add_ps(
        _mm256_mul_ps(p, t),
        _mm256_set1_ps(0.00548224701885f)
    );
    p = _mm256_add_ps(
        _mm256_mul_ps(p, t),
        _mm256_set1_ps(0.00677328547968f)
    );
    p = _mm256_add_ps(
        _mm256_mul_ps(p, t),
        _mm256_set1_ps(0.0267315137744f)
    );
    p = _mm256_add_ps(
        _mm256_mul_ps(p, t),
        _mm256_set1_ps(0.117834413397f)
    );
    p = _mm256_add_ps(
        _mm256_mul_ps(p, t),
        _mm256_set1_ps(1.41421387221f)
    );

    const __m256 angle = _mm256_mul_ps(
        _mm256_sqrt_ps(t),
        p
    );

    const __m256 pi = _mm256_set1_ps(PI);

    const __m256 result = _mm256_blendv_ps(
        _mm256_sub_ps(pi, angle),
        angle,
        _mm256_cmp_ps(cosine, zero, _CMP_GE_OQ)
    );

    const __m256 final_result = _mm256_and_ps(result, valid);

    _mm256_storeu_ps(r, final_result);
}