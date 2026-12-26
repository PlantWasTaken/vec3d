#include <geometry3d/aabb.h>
#include <immintrin.h>

float aabb3d_volume(aabb3d shape) {
    const float dx = shape.max.x - shape.min.x;
    const float dy = shape.max.y - shape.min.y;
    const float dz = shape.max.z - shape.min.z;
    return dx * dy * dz;
}

void aabb3dx8_volume(const aabb3dx8 *restrict shape, float r[8]) {
    const __m256 dx = _mm256_sub_ps(_mm256_loadu_ps(shape->max.x), _mm256_loadu_ps(shape->min.x));
    const __m256 dy = _mm256_sub_ps(_mm256_loadu_ps(shape->max.y), _mm256_loadu_ps(shape->min.y));
    const __m256 dz = _mm256_sub_ps(_mm256_loadu_ps(shape->max.z), _mm256_loadu_ps(shape->min.z));
    _mm256_storeu_ps(r, _mm256_mul_ps(_mm256_mul_ps(dx, dy), dz));
}
