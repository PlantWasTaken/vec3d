#include <immintrin.h>
#include <vec3d/arithmetic.h>

vec3d vec3d_neg(vec3d v) {
    vec3d sv = {-1.0f, -1.0f, -1.0f};
    return vec3d_mul(v, sv);
}

void vec3dx8_neg(
    const vec3dx8 *restrict v,
    vec3dx8 *restrict r
) {
    const __m256 sv = _mm256_set1_ps(-1.0f);

    vec3dx8 svx8;

    //broadcast sv to svx8
    _mm256_storeu_ps(svx8.x, sv);
    _mm256_storeu_ps(svx8.y, sv);
    _mm256_storeu_ps(svx8.z, sv);

    //mul
    vec3dx8_mul(v, &svx8, r);
}