#include <geometry3d/sphere.h>
#include <vec3d/vec3d.h>

#include <immintrin.h>

#include <rt2constants.h>

float sphere3d_area(sphere3d sphere) {
    return 4.0f * PI * sphere.radius * sphere.radius;
}

void sphere3dx8_area(
    const sphere3dx8 *restrict sphere,
    float r[8]
) {
    __m256 radius = _mm256_loadu_ps(sphere->radius);
    __m256 area = _mm256_mul_ps(
        _mm256_set1_ps(4.0f * PI),
        _mm256_mul_ps(radius, radius)
    );

    _mm256_storeu_ps(r, area);
}