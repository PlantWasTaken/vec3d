#include <immintrin.h>
#include <vec3d/arithmetic.h>

vec3d vec3d_scale(vec3d v, float s) {
    vec3d sv = {s, s, s};
    return vec3d_mul(v, sv);
}

void vec3dx8_scale(
    const vec3dx8 *restrict v,
    const float s,
    vec3dx8 *restrict r
) {
    const __m256 sv = _mm256_set1_ps(s);

    vec3dx8 svx8;

    //broadcast sv to svx8
    _mm256_storeu_ps(svx8.x, sv);
    _mm256_storeu_ps(svx8.y, sv);
    _mm256_storeu_ps(svx8.z, sv);

    //mul
    vec3dx8_mul(v, &svx8, r);
}