#include <vec3d/vector.h>

#include <immintrin.h>
#include <vec3d/types.h>
#include <math.h>

float vec3d_length(vec3d v) {
    float len = vec3d_length_sq(v);
    return sqrtf(len);

}

void vec3dx8_length(
    const vec3dx8* restrict v, 
    float* restrict r
) {
    vec3dx8_length_sq(v, r);

    __m256 len = _mm256_loadu_ps(r);
    len = _mm256_sqrt_ps(len);

    _mm256_storeu_ps(r, len);
}
