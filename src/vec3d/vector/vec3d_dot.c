#include <vec3d/vector.h>

#include <immintrin.h>
#include <vec3d/types.h>

float vec3d_dot(vec3d a, vec3d b) {
    return a.x*b.x + a.y*b.y + a.z*b.z;
}

void vec3dx8_dot(
    const vec3dx8* restrict a, 
    const vec3dx8* restrict b, 
    float* restrict r
) {
    __m256 ax = _mm256_loadu_ps(a->x);
    __m256 ay = _mm256_loadu_ps(a->y);
    __m256 az = _mm256_loadu_ps(a->z);

    __m256 bx = _mm256_loadu_ps(b->x);
    __m256 by = _mm256_loadu_ps(b->y);
    __m256 bz = _mm256_loadu_ps(b->z);

    __m256 abx = _mm256_mul_ps(ax, bx);
    __m256 aby = _mm256_mul_ps(ay, by);
    __m256 abz = _mm256_mul_ps(az, bz);

    __m256 dot = _mm256_add_ps(_mm256_add_ps(abx, aby), abz);

    _mm256_storeu_ps(r, dot);
}
