#include <geometry3d/cone.h>
#include <immintrin.h>
#include <rt2constants.h>
#include <math.h>

float cone3d_area(cone3d shape) {
    const float slant = sqrtf(shape.radius * shape.radius + shape.height * shape.height);
    return PI * shape.radius * (shape.radius + slant);
}

void cone3dx8_area(const cone3dx8 *restrict shape, float r[8]) {
    const __m256 radius = _mm256_loadu_ps(shape->radius);
    const __m256 height = _mm256_loadu_ps(shape->height);
    const __m256 slant = _mm256_sqrt_ps(_mm256_add_ps(_mm256_mul_ps(radius, radius), _mm256_mul_ps(height, height)));
    _mm256_storeu_ps(r, _mm256_mul_ps(_mm256_mul_ps(_mm256_set1_ps(PI), radius), _mm256_add_ps(radius, slant)));
}
