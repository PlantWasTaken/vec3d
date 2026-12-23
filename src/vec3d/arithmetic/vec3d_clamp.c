#include <immintrin.h>
#include <vec3d/arithmetic.h>
#include <math.h>

vec3d vec3d_clamp(vec3d v, float min, float max) {
    vec3d r = {
        fmaxf(min, fminf(v.x, max)),
        fmaxf(min, fminf(v.y, max)),
        fmaxf(min, fminf(v.z, max))
    };

    return r;
}

void vec3dx8_clamp(
    const vec3dx8 *restrict v,
    float min,
    float max,
    vec3dx8 *restrict r
) {
    const __m256 vmin = _mm256_set1_ps(min);
    const __m256 vmax = _mm256_set1_ps(max);

    const __m256 vx = _mm256_loadu_ps(v->x);
    const __m256 vy = _mm256_loadu_ps(v->y);
    const __m256 vz = _mm256_loadu_ps(v->z);

    __m256 cx = _mm256_max_ps(vmin, _mm256_min_ps(vx, vmax));
    __m256 cy = _mm256_max_ps(vmin, _mm256_min_ps(vy, vmax));
    __m256 cz = _mm256_max_ps(vmin, _mm256_min_ps(vz, vmax));
    
    _mm256_storeu_ps(r->x, cx);
    _mm256_storeu_ps(r->y, cy);
    _mm256_storeu_ps(r->z, cz);
}