#include <vec3d/generate.h>
#include <geometry3d/types.h>

#include <immintrin.h>

vec3d aabb3d_random_in_volume(aabb3d box, vec3d u)
{
    const vec3d size = {
        .x = box.max.x - box.min.x,
        .y = box.max.y - box.min.y,
        .z = box.max.z - box.min.z
    };

    return (vec3d){
        .x = box.min.x + u.x * size.x,
        .y = box.min.y + u.y * size.y,
        .z = box.min.z + u.z * size.z
    };
}

void aabb3dx8_random_in_volume(
    const aabb3dx8 *restrict box,
    const vec3dx8 *restrict u,
    vec3dx8 *restrict r
) {
    const __m256 min_x = _mm256_loadu_ps(box->min.x);
    const __m256 min_y = _mm256_loadu_ps(box->min.y);
    const __m256 min_z = _mm256_loadu_ps(box->min.z);

    const __m256 max_x = _mm256_loadu_ps(box->max.x);
    const __m256 max_y = _mm256_loadu_ps(box->max.y);
    const __m256 max_z = _mm256_loadu_ps(box->max.z);

    const __m256 ux = _mm256_loadu_ps(u->x);
    const __m256 uy = _mm256_loadu_ps(u->y);
    const __m256 uz = _mm256_loadu_ps(u->z);

    const __m256 x = _mm256_add_ps(
        min_x,
        _mm256_mul_ps(ux, _mm256_sub_ps(max_x, min_x))
    );

    const __m256 y = _mm256_add_ps(
        min_y,
        _mm256_mul_ps(uy, _mm256_sub_ps(max_y, min_y))
    );

    const __m256 z = _mm256_add_ps(
        min_z,
        _mm256_mul_ps(uz, _mm256_sub_ps(max_z, min_z))
    );

    _mm256_storeu_ps(r->x, x);
    _mm256_storeu_ps(r->y, y);
    _mm256_storeu_ps(r->z, z);
}
