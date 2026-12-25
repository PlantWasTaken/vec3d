#include <geometry3d/sphere.h>
#include <vec3d/vec3d.h>

#include <immintrin.h>

#include <rt2constants.h>

vec3d sphere3d_closest_point(sphere3d sphere, vec3d point) {
    vec3d direction = vec3d_sub(point, sphere.center);
    float distance_sq = vec3d_length_sq(direction);
    float inv_distance = 1.0f / sqrtf(fmaxf(distance_sq, EPSILON * EPSILON));

    float scale = fminf(sphere.radius * inv_distance, 1.0f);

    return vec3d_add(
        sphere.center,
        vec3d_scale(direction, scale)
    );
}

void sphere3dx8_closest_point(
    const sphere3dx8 *restrict sphere,
    const vec3dx8 *restrict point,
    vec3dx8 *restrict r
) {
    vec3dx8 direction;
    vec3dx8_sub(point, &sphere->center, &direction);

    __m256 dx = _mm256_loadu_ps(direction.x);
    __m256 dy = _mm256_loadu_ps(direction.y);
    __m256 dz = _mm256_loadu_ps(direction.z);

    __m256 distance_sq = _mm256_add_ps(
        _mm256_add_ps(
            _mm256_mul_ps(dx, dx),
            _mm256_mul_ps(dy, dy)
        ),
        _mm256_mul_ps(dz, dz)
    );

    __m256 safe_distance_sq = _mm256_max_ps(
        distance_sq,
        _mm256_set1_ps(EPSILON * EPSILON)
    );

    __m256 distance = _mm256_sqrt_ps(safe_distance_sq);

    __m256 inv_distance = _mm256_div_ps(
        _mm256_set1_ps(1.0f),
        distance
    );

    __m256 radius = _mm256_loadu_ps(sphere->radius);
    __m256 scale = _mm256_min_ps(
        _mm256_mul_ps(radius, inv_distance),
        _mm256_set1_ps(1.0f)
    );

    _mm256_storeu_ps(
        r->x,
        _mm256_add_ps(
            _mm256_loadu_ps(sphere->center.x),
            _mm256_mul_ps(dx, scale)
        )
    );

    _mm256_storeu_ps(
        r->y,
        _mm256_add_ps(
            _mm256_loadu_ps(sphere->center.y),
            _mm256_mul_ps(dy, scale)
        )
    );

    _mm256_storeu_ps(
        r->z,
        _mm256_add_ps(
            _mm256_loadu_ps(sphere->center.z),
            _mm256_mul_ps(dz, scale)
        )
    );
}