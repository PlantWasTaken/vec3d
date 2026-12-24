#include <vec3d/rotate.h> 

#include <immintrin.h>
#include <vec3d/arithmetic.h> 
#include <math.h>

vec3d vec3d_rotate_y(vec3d v, float angle)
{
    const float c = cosf(angle);
    const float s = sinf(angle);

    return (vec3d) {
        .x = v.x * c + v.z * s,
        .y = v.y,
        .z = -v.x * s + v.z * c
    };
}

void vec3dx8_rotate_y(
    const vec3dx8 *restrict v,
    const float angle,
    vec3dx8 *restrict r
) {
    const __m256 c = _mm256_set1_ps(cosf(angle));
    const __m256 s = _mm256_set1_ps(sinf(angle));

    const __m256 x = _mm256_loadu_ps(v->x);
    const __m256 y = _mm256_loadu_ps(v->y);
    const __m256 z = _mm256_loadu_ps(v->z);

    const __m256 rx = _mm256_add_ps(
        _mm256_mul_ps(x, c),
        _mm256_mul_ps(z, s)
    );

    const __m256 ry = y;

    const __m256 rz = _mm256_add_ps(
        _mm256_mul_ps(_mm256_sub_ps(_mm256_setzero_ps(), x), s),
        _mm256_mul_ps(z, c)
    );

    _mm256_storeu_ps(r->x, rx);
    _mm256_storeu_ps(r->y, ry);
    _mm256_storeu_ps(r->z, rz);
}