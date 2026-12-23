#include <vec3d/vector.h>

#include <immintrin.h>
#include <vec3d/types.h>
#include <vec3d/arithmetic.h>

vec3d vec3d_reflect_norm(vec3d v, vec3d n)
{
    float scale = 2.0f * vec3d_dot(v, n);
    return vec3d_sub(v, vec3d_scale(n, scale));
}

void vec3dx8_reflect_norm(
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

    __m256 dot = _mm256_add_ps(
        _mm256_add_ps(
            _mm256_mul_ps(vx, nx),
            _mm256_mul_ps(vy, ny)
        ),
        _mm256_mul_ps(vz, nz)
    );

    __m256 scale = _mm256_mul_ps(
        _mm256_set1_ps(2.0f), dot
    );

    _mm256_storeu_ps(r->x,
        _mm256_sub_ps(vx, _mm256_mul_ps(nx, scale)));

    _mm256_storeu_ps(r->y,
        _mm256_sub_ps(vy, _mm256_mul_ps(ny, scale)));

    _mm256_storeu_ps(r->z,
        _mm256_sub_ps(vz, _mm256_mul_ps(nz, scale)));
}