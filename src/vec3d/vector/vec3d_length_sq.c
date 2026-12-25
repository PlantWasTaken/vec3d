#include <vec3d/vector.h>

#include <immintrin.h>
#include <vec3d/types.h>

#include <vec3d/arithmetic.h>

float vec3d_length_sq(vec3d v) {
    return vec3d_sum(vec3d_mul(v ,v));
}

void vec3dx8_length_sq(
    const vec3dx8* restrict v, 
    float* restrict r)
{
    __m256 vx = _mm256_loadu_ps(v->x);
    __m256 vy = _mm256_loadu_ps(v->y);
    __m256 vz = _mm256_loadu_ps(v->z);

    __m256 xx = _mm256_mul_ps(vx, vx);
    __m256 yy = _mm256_mul_ps(vy, vy);
    __m256 zz = _mm256_mul_ps(vz, vz);

    __m256 result = _mm256_add_ps(
        _mm256_add_ps(xx, yy), zz
    );

    _mm256_storeu_ps(r, result);
}
