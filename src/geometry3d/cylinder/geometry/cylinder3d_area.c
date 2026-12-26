#include <geometry3d/cylinder.h>
#include <immintrin.h>
#include <rt2constants.h>

float cylinder3d_area(cylinder3d shape) {
    return 2.0f * PI * shape.radius * (shape.radius + shape.height);
}

void cylinder3dx8_area(const cylinder3dx8 *restrict shape, float r[8]) {
    const __m256 radius = _mm256_loadu_ps(shape->radius);
    const __m256 height = _mm256_loadu_ps(shape->height);
    const __m256 area = _mm256_mul_ps(_mm256_mul_ps(_mm256_set1_ps(2.0f * PI), radius), _mm256_add_ps(radius, height));
    _mm256_storeu_ps(r, area);
}
