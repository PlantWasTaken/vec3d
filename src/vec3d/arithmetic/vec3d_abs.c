#include <immintrin.h>
#include <vec3d/arithmetic.h>
#include <math.h>

vec3d vec3d_abs(vec3d v) {
    return (vec3d){fabsf(v.x), fabsf(v.y), fabsf(v.z)};

}

void vec3dx8_abs(
    const vec3dx8 *restrict v,
    vec3dx8 *restrict r
) {
    __m256 sign_mask = _mm256_set1_ps(-0.0f); // 0x80000000

    __m256 vx = _mm256_loadu_ps(v->x);
    __m256 vy = _mm256_loadu_ps(v->y);
    __m256 vz = _mm256_loadu_ps(v->z);

    __m256 abs_vx = _mm256_andnot_ps(sign_mask, vx);
    __m256 abs_vy = _mm256_andnot_ps(sign_mask, vy);
    __m256 abs_vz = _mm256_andnot_ps(sign_mask, vz);


    _mm256_storeu_ps(r->x, abs_vx);
    _mm256_storeu_ps(r->y, abs_vy);
    _mm256_storeu_ps(r->z, abs_vz);
}