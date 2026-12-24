#include <vec3d/generate.h>
#include <math.h>
#include <vec3d/constants.h>

#include <vec3d/vector.h>

#include <m256/m256.h>
#include <immintrin.h>

vec3d vec3d_random_in_sphere_surface_at(
    vec3d center,
    float radius,
    vec3d u
)
{
    const vec3d direction = vec3d_random_on_sphere(u);

    return (vec3d){
        .x = center.x + radius * direction.x,
        .y = center.y + radius * direction.y,
        .z = center.z + radius * direction.z
    };
}

void vec3dx8_random_in_sphere_surface_at(
    const vec3dx8 *restrict center,
    float radius,
    const vec3dx8 *restrict u,
    vec3dx8 *restrict r
)
{
    vec3dx8 direction;
    vec3dx8_random_on_sphere(u, &direction);

    const __m256 radius_v = _mm256_set1_ps(radius);

    const __m256 cx = _mm256_loadu_ps(center->x);
    const __m256 cy = _mm256_loadu_ps(center->y);
    const __m256 cz = _mm256_loadu_ps(center->z);

    const __m256 dx = _mm256_loadu_ps(direction.x);
    const __m256 dy = _mm256_loadu_ps(direction.y);
    const __m256 dz = _mm256_loadu_ps(direction.z);

    _mm256_storeu_ps(
        r->x,
        _mm256_add_ps(cx, _mm256_mul_ps(radius_v, dx))
    );

    _mm256_storeu_ps(
        r->y,
        _mm256_add_ps(cy, _mm256_mul_ps(radius_v, dy))
    );

    _mm256_storeu_ps(
        r->z,
        _mm256_add_ps(cz, _mm256_mul_ps(radius_v, dz))
    );
}