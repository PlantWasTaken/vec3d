#include <ray/arithmetic.h>
#include <vec3d/vec3d.h>
#include <stdbool.h>
#include <immintrin.h>
#include <math.h>
#include <float.h>

bool ray3d_is_valid(ray3d ray)
{
    return isfinite(ray.origin.x) &&
           isfinite(ray.origin.y) &&
           isfinite(ray.origin.z) &&
           isfinite(ray.direction.x) &&
           isfinite(ray.direction.y) &&
           isfinite(ray.direction.z) &&
           (ray.direction.x != 0.0f ||
            ray.direction.y != 0.0f ||
            ray.direction.z != 0.0f);
}

void ray3dx8_is_valid(
    const ray3dx8 *restrict ray,
    uint32_t *restrict ret
) {
    const __m256 zero = _mm256_setzero_ps();
    const __m256 max = _mm256_set1_ps(FLT_MAX);
    const __m256 min = _mm256_set1_ps(-FLT_MAX);

    __m256 finite = _mm256_and_ps(
        _mm256_and_ps(
            _mm256_and_ps(
                _mm256_cmp_ps(_mm256_loadu_ps(ray->origin.x), min, _CMP_GE_OQ),
                _mm256_cmp_ps(_mm256_loadu_ps(ray->origin.x), max, _CMP_LE_OQ)
            ),
            _mm256_and_ps(
                _mm256_cmp_ps(_mm256_loadu_ps(ray->origin.y), min, _CMP_GE_OQ),
                _mm256_cmp_ps(_mm256_loadu_ps(ray->origin.y), max, _CMP_LE_OQ)
            )
        ),
        _mm256_and_ps(
            _mm256_and_ps(
                _mm256_cmp_ps(_mm256_loadu_ps(ray->origin.z), min, _CMP_GE_OQ),
                _mm256_cmp_ps(_mm256_loadu_ps(ray->origin.z), max, _CMP_LE_OQ)
            ),
            _mm256_and_ps(
                _mm256_and_ps(
                    _mm256_cmp_ps(_mm256_loadu_ps(ray->direction.x), min, _CMP_GE_OQ),
                    _mm256_cmp_ps(_mm256_loadu_ps(ray->direction.x), max, _CMP_LE_OQ)
                ),
                _mm256_and_ps(
                    _mm256_and_ps(
                        _mm256_cmp_ps(_mm256_loadu_ps(ray->direction.y), min, _CMP_GE_OQ),
                        _mm256_cmp_ps(_mm256_loadu_ps(ray->direction.y), max, _CMP_LE_OQ)
                    ),
                    _mm256_and_ps(
                        _mm256_cmp_ps(_mm256_loadu_ps(ray->direction.z), min, _CMP_GE_OQ),
                        _mm256_cmp_ps(_mm256_loadu_ps(ray->direction.z), max, _CMP_LE_OQ)
                    )
                )
            )
        )
    );

    __m256 nonzero = _mm256_or_ps(
        _mm256_or_ps(
            _mm256_cmp_ps(_mm256_loadu_ps(ray->direction.x), zero, _CMP_NEQ_UQ),
            _mm256_cmp_ps(_mm256_loadu_ps(ray->direction.y), zero, _CMP_NEQ_UQ)
        ),
        _mm256_cmp_ps(_mm256_loadu_ps(ray->direction.z), zero, _CMP_NEQ_UQ)
    );

    __m256 valid = _mm256_and_ps(finite, nonzero);

    const __m256i ones = _mm256_set1_epi32(1);
    __m256i result = _mm256_and_si256(
        _mm256_castps_si256(valid),
        ones
    );

    _mm256_storeu_si256((__m256i *)ret, result);
}