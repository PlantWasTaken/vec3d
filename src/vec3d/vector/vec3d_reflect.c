#include <vec3d/vector.h>

#include <immintrin.h>
#include <vec3d/types.h>
#include <vec3d/arithmetic.h>

vec3d vec3d_reflect(vec3d v, vec3d n)
{
    float nn = vec3d_dot(n, n);
    float s = (nn == 0.0f);

    float scale = 2.0f * vec3d_dot(v, n) / (nn + s);

    return vec3d_sub(v, vec3d_scale(n, scale));
}

void vec3dx8_reflect(
    const vec3dx8 *restrict v,
    const vec3dx8 *restrict n,
    vec3dx8 *restrict r
) {
    __m256 vx = _mm256_loadu_ps(v->x);
    __m256 vy = _mm256_loadu_ps(v->y);
    __m256 vz = _mm256_loadu_ps(v->z);

    __m256 nx = _mm256_loadu_ps(n->x);
    __m256 ny = _mm256_loadu_ps(n->y);
    __m256 nz = _mm256_loadu_ps(n->z);

    __m256 vn = _mm256_add_ps(
        _mm256_add_ps(_mm256_mul_ps(vx, nx), _mm256_mul_ps(vy, ny)),
        _mm256_mul_ps(vz, nz)
    );

    __m256 nn = _mm256_add_ps(
        _mm256_add_ps(_mm256_mul_ps(nx, nx), _mm256_mul_ps(ny, ny)),
        _mm256_mul_ps(nz, nz)
    );

    __m256 zero = _mm256_setzero_ps();
    __m256 mask = _mm256_cmp_ps(nn, zero, _CMP_EQ_OQ);

    nn = _mm256_blendv_ps(nn, _mm256_set1_ps(1.0f), mask);

    __m256 scale = _mm256_div_ps(
        _mm256_mul_ps(_mm256_set1_ps(2.0f), vn),
        nn
    );

    _mm256_storeu_ps(r->x, _mm256_sub_ps(vx, _mm256_mul_ps(nx, scale)));
    _mm256_storeu_ps(r->y, _mm256_sub_ps(vy, _mm256_mul_ps(ny, scale)));
    _mm256_storeu_ps(r->z, _mm256_sub_ps(vz, _mm256_mul_ps(nz, scale)));
}