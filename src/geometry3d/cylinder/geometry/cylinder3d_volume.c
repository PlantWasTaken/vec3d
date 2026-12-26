#include <geometry3d/cylinder.h>
#include <immintrin.h>
#include <rt2constants.h>

float cylinder3d_volume(cylinder3d shape) {
    return PI * shape.radius * shape.radius * shape.height;
}

void cylinder3dx8_volume(const cylinder3dx8 *restrict shape, float r[8]) {
    const __m256 radius = _mm256_loadu_ps(shape->radius);
    const __m256 height = _mm256_loadu_ps(shape->height);
    const __m256 volume = _mm256_mul_ps(_mm256_mul_ps(_mm256_set1_ps(PI), _mm256_mul_ps(radius, radius)), height);
    _mm256_storeu_ps(r, volume);
}
