#include <geometry3d/disk.h>
#include <immintrin.h>
#include <rt2constants.h>

float disk3d_area(disk3d shape) {
    return PI * shape.radius * shape.radius;
}

void disk3dx8_area(const disk3dx8 *restrict shape, float r[8]) {
    const __m256 radius = _mm256_loadu_ps(shape->radius);
    const __m256 area = _mm256_mul_ps(_mm256_set1_ps(PI), _mm256_mul_ps(radius, radius));
    _mm256_storeu_ps(r, area);
}
