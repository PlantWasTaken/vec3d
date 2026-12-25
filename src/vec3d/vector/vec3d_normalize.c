#include <vec3d/vector.h>

#include <immintrin.h>
#include <vec3d/types.h>
#include <vec3d/arithmetic.h>

vec3d vec3d_normalize(vec3d v) {
    float len = vec3d_length(v);

    float s = (len == 0.0f);
    len = 1*s + len;

    float rcp_len = 1.0f / len;
    return vec3d_scale(v, rcp_len);
}

void vec3dx8_normalize(const vec3dx8* restrict v, vec3dx8* restrict r)
{
    float lengths[8];

    vec3dx8_length(v, lengths);

    __m256 len = _mm256_loadu_ps(lengths);
    __m256 inv_len = _mm256_div_ps(_mm256_set1_ps(1.0f), len);

    __m256 x = _mm256_loadu_ps(v->x);
    __m256 y = _mm256_loadu_ps(v->y);
    __m256 z = _mm256_loadu_ps(v->z);

    _mm256_storeu_ps(r->x, _mm256_mul_ps(x, inv_len));
    _mm256_storeu_ps(r->y, _mm256_mul_ps(y, inv_len));
    _mm256_storeu_ps(r->z, _mm256_mul_ps(z, inv_len));
}
