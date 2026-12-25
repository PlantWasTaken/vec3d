#include <geometry3d/sphere.h>
#include <vec3d/vec3d.h>

#include <immintrin.h>

#include <rt2constants.h>

float sphere3d_volume(sphere3d sphere) {
    return (4.0f / 3.0f) * PI * sphere.radius * sphere.radius * sphere.radius;
}

void sphere3dx8_volume(
    const sphere3dx8 *restrict sphere,
    float r[8]
) {
    __m256 radius = _mm256_loadu_ps(sphere->radius);
    __m256 factor = _mm256_set1_ps((4.0f / 3.0f) * PI);

    __m256 volume = _mm256_mul_ps(
        _mm256_mul_ps(
            _mm256_mul_ps(factor, radius),
            radius
        ),
        radius
    );

    _mm256_storeu_ps(r, volume);
}