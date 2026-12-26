#include <geometry3d/aabb.h>
#include <immintrin.h>
#include <math.h>

float aabb3d_area(aabb3d shape) {
    const float dx = shape.max.x - shape.min.x;
    const float dy = shape.max.y - shape.min.y;
    const float dz = shape.max.z - shape.min.z;
    return 2.0f * (dx * dy + dx * dz + dy * dz);
}

void aabb3dx8_area(const aabb3dx8 *restrict shape, float r[8]) {
    const __m256 dx = _mm256_sub_ps(_mm256_loadu_ps(shape->max.x), _mm256_loadu_ps(shape->min.x));
    const __m256 dy = _mm256_sub_ps(_mm256_loadu_ps(shape->max.y), _mm256_loadu_ps(shape->min.y));
    const __m256 dz = _mm256_sub_ps(_mm256_loadu_ps(shape->max.z), _mm256_loadu_ps(shape->min.z));
    const __m256 xy = _mm256_mul_ps(dx, dy);
    const __m256 xz = _mm256_mul_ps(dx, dz);
    const __m256 yz = _mm256_mul_ps(dy, dz);
    _mm256_storeu_ps(r, _mm256_mul_ps(_mm256_set1_ps(2.0f), _mm256_add_ps(_mm256_add_ps(xy, xz), yz)));
}
