#include <vec3d/generate.h>
#include <immintrin.h>

vec3d quad3d_random_on_surface(quad3d quad, vec3d u)
{
    return (vec3d){
        quad.corner.x + u.x * quad.u_axis.x + u.y * quad.v_axis.x,
        quad.corner.y + u.x * quad.u_axis.y + u.y * quad.v_axis.y,
        quad.corner.z + u.x * quad.u_axis.z + u.y * quad.v_axis.z
    };
}

void quad3dx8_random_on_surface(const quad3dx8 *restrict quad, const vec3dx8 *restrict u, vec3dx8 *restrict out)
{
    const __m256 su = _mm256_loadu_ps(u->x);
    const __m256 sv = _mm256_loadu_ps(u->y);

    _mm256_storeu_ps(out->x,
        _mm256_add_ps(_mm256_loadu_ps(quad->corner.x),
            _mm256_add_ps(_mm256_mul_ps(su, _mm256_loadu_ps(quad->u_axis.x)), _mm256_mul_ps(sv, _mm256_loadu_ps(quad->v_axis.x)))));
    _mm256_storeu_ps(out->y,
        _mm256_add_ps(_mm256_loadu_ps(quad->corner.y),
            _mm256_add_ps(_mm256_mul_ps(su, _mm256_loadu_ps(quad->u_axis.y)), _mm256_mul_ps(sv, _mm256_loadu_ps(quad->v_axis.y)))));
    _mm256_storeu_ps(out->z,
        _mm256_add_ps(_mm256_loadu_ps(quad->corner.z),
            _mm256_add_ps(_mm256_mul_ps(su, _mm256_loadu_ps(quad->u_axis.z)), _mm256_mul_ps(sv, _mm256_loadu_ps(quad->v_axis.z)))));
}
