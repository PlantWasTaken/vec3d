#include <vec3d/generate.h>
#include <rt2constants.h>

#include <m256/m256.h>
#include <immintrin.h>

vec3d sphere3d_random_on_surface(sphere3d sphere, vec3d u)
{
    const vec3d direction = vec3d_random_on_sphere(u);

    return (vec3d){
        .x = sphere.center.x + sphere.radius * direction.x,
        .y = sphere.center.y + sphere.radius * direction.y,
        .z = sphere.center.z + sphere.radius * direction.z
    };
}

void sphere3dx8_random_on_surface(
    const sphere3dx8 *restrict sphere,
    const vec3dx8 *restrict u,
    vec3dx8 *restrict r
)
{
    vec3dx8 direction;
    vec3dx8_random_on_sphere(u, &direction);

    const __m256 radius_v = _mm256_loadu_ps(sphere->radius);

    const __m256 cx = _mm256_loadu_ps(sphere->center.x);
    const __m256 cy = _mm256_loadu_ps(sphere->center.y);
    const __m256 cz = _mm256_loadu_ps(sphere->center.z);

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
