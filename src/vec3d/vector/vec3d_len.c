#include <vec3d/vector.h>

#include <immintrin.h>
#include <vec3d/types.h>
#include <math.h>

float vec3d_len(vec3d v) {
    float len = vec3d_len_sq(v);
    return sqrtf(len);

}

void vec3dx8_len(
    const vec3dx8* restrict v, 
    float* restrict r
) {
    vec3dx8_len_sq(v, r);

    __m256 len = _mm256_loadu_ps(r);
    len = _mm256_sqrt_ps(len);

    _mm256_storeu_ps(r, len);
}
