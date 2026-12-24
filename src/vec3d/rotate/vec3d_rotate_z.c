#include <vec3d/rotate.h> 

#include <immintrin.h>
#include <vec3d/arithmetic.h> 
#include <math.h>

vec3d vec3d_rotate_z(vec3d v, float angle)
{
    const float c = cosf(angle);
    const float s = sinf(angle);

    return (vec3d) {
        .x = v.x * c - v.y * s,
        .y = v.x * s + v.y * c,
        .z = v.z
    };
}

void vec3dx8_rotate_z(
    const vec3dx8 *restrict v,
    const float angle,
    vec3dx8 *restrict r
) {
    const __m256 c = _mm256_set1_ps(cosf(angle));
    const __m256 s = _mm256_set1_ps(sinf(angle));

    const __m256 x = _mm256_loadu_ps(v->x);
    const __m256 y = _mm256_loadu_ps(v->y);
    const __m256 z = _mm256_loadu_ps(v->z);

    const __m256 rx = _mm256_sub_ps(
        _mm256_mul_ps(x, c),
        _mm256_mul_ps(y, s)
    );

    const __m256 ry = _mm256_add_ps(
        _mm256_mul_ps(x, s),
        _mm256_mul_ps(y, c)
    );

    const __m256 rz = z;

    _mm256_storeu_ps(r->x, rx);
    _mm256_storeu_ps(r->y, ry);
    _mm256_storeu_ps(r->z, rz);
}