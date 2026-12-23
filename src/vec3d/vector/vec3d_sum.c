#include <vec3d/vector.h>

#include <immintrin.h>
#include <vec3d/types.h>

float vec3d_sum(vec3d v) {
    return v.x + v.y + v.z;
}

void vec3dx8_sum(const vec3dx8* restrict v, float* restrict r) {
    __m256 vx = _mm256_loadu_ps(v->x);
    __m256 vy = _mm256_loadu_ps(v->y);
    __m256 vz = _mm256_loadu_ps(v->z);

    __m256 sv = _mm256_add_ps(vx, vy);
    sv = _mm256_add_ps(sv, vz);

    _mm256_storeu_ps(r, sv);
}
