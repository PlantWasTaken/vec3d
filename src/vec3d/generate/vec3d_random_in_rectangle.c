#include <vec3d/generate.h>
#include <math.h>
#include <vec3d/constants.h>

#include <vec3d/vector.h>

#include <m256/m256.h>
#include <immintrin.h>

vec3d vec3d_random_in_rectangle(
    vec3d center,
    vec3d u_axis,
    vec3d v_axis,
    vec3d u
)
{
    const float x = 2.0f * u.x - 1.0f;
    const float y = 2.0f * u.y - 1.0f;

    return (vec3d){
        .x = center.x + x * u_axis.x + y * v_axis.x,
        .y = center.y + x * u_axis.y + y * v_axis.y,
        .z = center.z + x * u_axis.z + y * v_axis.z
    };
}

void vec3dx8_random_in_rectangle(
    const vec3dx8 *restrict center,
    const vec3dx8 *restrict u_axis,
    const vec3dx8 *restrict v_axis,
    const vec3dx8 *restrict u,
    vec3dx8 *restrict r
)
{
    const __m256 one = _mm256_set1_ps(1.0f);
    const __m256 two = _mm256_set1_ps(2.0f);

    const __m256 ux = _mm256_sub_ps(
        _mm256_mul_ps(two, _mm256_loadu_ps(u->x)),
        one
    );

    const __m256 uy = _mm256_sub_ps(
        _mm256_mul_ps(two, _mm256_loadu_ps(u->y)),
        one
    );

    const __m256 cx = _mm256_loadu_ps(center->x);
    const __m256 cy = _mm256_loadu_ps(center->y);
    const __m256 cz = _mm256_loadu_ps(center->z);

    const __m256 uax = _mm256_loadu_ps(u_axis->x);
    const __m256 uay = _mm256_loadu_ps(u_axis->y);
    const __m256 uaz = _mm256_loadu_ps(u_axis->z);

    const __m256 vax = _mm256_loadu_ps(v_axis->x);
    const __m256 vay = _mm256_loadu_ps(v_axis->y);
    const __m256 vaz = _mm256_loadu_ps(v_axis->z);

    _mm256_storeu_ps(r->x,
        _mm256_add_ps(cx,
            _mm256_add_ps(
                _mm256_mul_ps(ux, uax),
                _mm256_mul_ps(uy, vax)
            )
        )
    );

    _mm256_storeu_ps(r->y,
        _mm256_add_ps(cy,
            _mm256_add_ps(
                _mm256_mul_ps(ux, uay),
                _mm256_mul_ps(uy, vay)
            )
        )
    );

    _mm256_storeu_ps(r->z,
        _mm256_add_ps(cz,
            _mm256_add_ps(
                _mm256_mul_ps(ux, uaz),
                _mm256_mul_ps(uy, vaz)
            )
        )
    );
}