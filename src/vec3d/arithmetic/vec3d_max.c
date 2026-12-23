#include <immintrin.h>
#include <vec3d/arithmetic.h>
#include <math.h>

vec3d vec3d_max(vec3d a, vec3d b) {
    vec3d r = {fmaxf(a.x, b.x), fmaxf(a.y, b.y), fmaxf(a.z, b.z)};
    return r;
}

void vec3dx8_max(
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

    __m256 mx = _mm256_max_ps(ax, bx);
    __m256 my = _mm256_max_ps(ay, by);
    __m256 mz = _mm256_max_ps(az, bz);


    _mm256_storeu_ps(r->x, mx);
    _mm256_storeu_ps(r->y, my);
    _mm256_storeu_ps(r->z, mz);
}
