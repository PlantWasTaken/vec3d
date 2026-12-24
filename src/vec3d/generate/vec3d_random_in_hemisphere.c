#include <vec3d/generate.h>
#include <vec3d/vector.h>
#include <vec3d/constants.h>

#include <m256/m256.h>
#include <immintrin.h>

vec3d vec3d_random_in_hemisphere(vec3d n, vec3d u)
{
    vec3d r = vec3d_random_on_sphere(u);

    const float dot = vec3d_dot(r, n);

    if (dot < 0.0f)
    {
        r.x = -r.x;
        r.y = -r.y;
        r.z = -r.z;
    }

    return r;
}

void vec3dx8_random_in_hemisphere(
    const vec3dx8 *restrict n,
    const vec3dx8 *restrict u,
    vec3dx8 *restrict r
)
{
    const __m256 zero = _mm256_setzero_ps();

    const __m256 nx = _mm256_loadu_ps(n->x);
    const __m256 ny = _mm256_loadu_ps(n->y);
    const __m256 nz = _mm256_loadu_ps(n->z);

    const __m256 ux = _mm256_loadu_ps(u->x);
    const __m256 uy = _mm256_loadu_ps(u->y);

    const __m256 z = _mm256_sub_ps(
        _mm256_set1_ps(1.0f),
        _mm256_mul_ps(_mm256_set1_ps(2.0f), ux)
    );

    const __m256 theta = _mm256_mul_ps(
        _mm256_set1_ps(PI2),
        uy
    );

    const __m256 radius = _mm256_sqrt_ps(
        _mm256_sub_ps(
            _mm256_set1_ps(1.0f),
            _mm256_mul_ps(z, z)
        )
    );

    __m256 x = _mm256_mul_ps(
        radius,
        rt_mm256_cosf_approx(theta)
    );

    __m256 y = _mm256_mul_ps(
        radius,
        rt_mm256_sinf_approx(theta)
    );

    const __m256 dot = _mm256_add_ps(
        _mm256_add_ps(
            _mm256_mul_ps(nx, x),
            _mm256_mul_ps(ny, y)
        ),
        _mm256_mul_ps(nz, z)
    );

    const __m256 flip = _mm256_cmp_ps(dot, zero, _CMP_LT_OQ);
    const __m256 sign = _mm256_blendv_ps(
        _mm256_set1_ps(1.0f),
        _mm256_set1_ps(-1.0f),
        flip
    );

    x = _mm256_mul_ps(x, sign);
    y = _mm256_mul_ps(y, sign);

    _mm256_storeu_ps(r->x, x);
    _mm256_storeu_ps(r->y, y);
    _mm256_storeu_ps(r->z, _mm256_mul_ps(z, sign));
}