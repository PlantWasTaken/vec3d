#include <geometry3d/cone.h>
#include <immintrin.h>
#include <rt2constants.h>

float cone3d_volume(cone3d shape) {
    return (1.0f / 3.0f) * PI * shape.radius * shape.radius * shape.height;
}

void cone3dx8_volume(const cone3dx8 *restrict shape, float r[8]) {
    const __m256 radius = _mm256_loadu_ps(shape->radius);
    const __m256 height = _mm256_loadu_ps(shape->height);
    _mm256_storeu_ps(r, _mm256_mul_ps(_mm256_mul_ps(_mm256_set1_ps((1.0f / 3.0f) * PI), _mm256_mul_ps(radius, radius)), height));
}
