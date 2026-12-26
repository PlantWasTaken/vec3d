#include <vec3d/generate.h>
#include <math.h>
#include <rt2constants.h>

#include <m256/m256.h>
#include <immintrin.h>

vec3d triangle3d_random_on_surface(triangle3d triangle, vec3d u)
{
    const float s = sqrtf(u.x);

    const float w0 = 1.0f - s;
    const float w1 = s * (1.0f - u.y);
    const float w2 = s * u.y;

    return (vec3d){
        .x = w0 * triangle.a.x + w1 * triangle.b.x + w2 * triangle.c.x,
        .y = w0 * triangle.a.y + w1 * triangle.b.y + w2 * triangle.c.y,
        .z = w0 * triangle.a.z + w1 * triangle.b.z + w2 * triangle.c.z
    };
}

void triangle3dx8_random_on_surface(
    const triangle3dx8 *restrict triangle,
    const vec3dx8 *restrict u,
    vec3dx8 *restrict r
)
{
    const __m256 one = _mm256_set1_ps(1.0f);

    const __m256 ux = _mm256_loadu_ps(u->x);
    const __m256 uy = _mm256_loadu_ps(u->y);

    const __m256 s = _mm256_sqrt_ps(ux);

    const __m256 w0 = _mm256_sub_ps(one, s);
    const __m256 w1 = _mm256_mul_ps(
        s, _mm256_sub_ps(one, uy)
    );
    const __m256 w2 = _mm256_mul_ps(s, uy);

    const __m256 ax = _mm256_loadu_ps(triangle->a.x);
    const __m256 ay = _mm256_loadu_ps(triangle->a.y);
    const __m256 az = _mm256_loadu_ps(triangle->a.z);

    const __m256 bx = _mm256_loadu_ps(triangle->b.x);
    const __m256 by = _mm256_loadu_ps(triangle->b.y);
    const __m256 bz = _mm256_loadu_ps(triangle->b.z);

    const __m256 cx = _mm256_loadu_ps(triangle->c.x);
    const __m256 cy = _mm256_loadu_ps(triangle->c.y);
    const __m256 cz = _mm256_loadu_ps(triangle->c.z);

    const __m256 rx = _mm256_add_ps(
        _mm256_add_ps(
            _mm256_mul_ps(w0, ax),
            _mm256_mul_ps(w1, bx)
        ),
        _mm256_mul_ps(w2, cx)
    );

    const __m256 ry = _mm256_add_ps(
        _mm256_add_ps(
            _mm256_mul_ps(w0, ay),
            _mm256_mul_ps(w1, by)
        ),
        _mm256_mul_ps(w2, cy)
    );

    const __m256 rz = _mm256_add_ps(
        _mm256_add_ps(
            _mm256_mul_ps(w0, az),
            _mm256_mul_ps(w1, bz)
        ),
        _mm256_mul_ps(w2, cz)
    );

    _mm256_storeu_ps(r->x, rx);
    _mm256_storeu_ps(r->y, ry);
    _mm256_storeu_ps(r->z, rz);
}
