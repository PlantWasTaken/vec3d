#include <immintrin.h>
#include <vec3d/arithmetic.h> //link

vec3d vec3d_add(vec3d a, vec3d b) {
    return (vec3d) {
        a.x + b.x,
        a.y + b.y,
        a.z + b.z
    };
}

void vec3dx8_add(
    const vec3dx8* restrict a,
    const vec3dx8* restrict b,
    vec3dx8* restrict r
) {
    __m256 ax = _mm256_loadu_ps(a->x);
    __m256 ay = _mm256_loadu_ps(a->y);
    __m256 az = _mm256_loadu_ps(a->z);

    __m256 bx = _mm256_loadu_ps(b->x);
    __m256 by = _mm256_loadu_ps(b->y);
    __m256 bz = _mm256_loadu_ps(b->z);

    __m256 sx = _mm256_add_ps(ax, bx);
    __m256 sy = _mm256_add_ps(ay, by);
    __m256 sz = _mm256_add_ps(az, bz);

    _mm256_storeu_ps(r->x, sx);
    _mm256_storeu_ps(r->y, sy);
    _mm256_storeu_ps(r->z, sz);
} 

