#include <geometry3d/torus.h>
#include <immintrin.h>
#include <rt2constants.h>

float torus3d_area(torus3d shape) {
    return 4.0f * PI * PI * shape.radius * shape.minor_radius;
}

void torus3dx8_area(const torus3dx8 *restrict shape, float r[8]) {
    const __m256 radius = _mm256_loadu_ps(shape->radius);
    const __m256 minor_radius = _mm256_loadu_ps(shape->minor_radius);
    _mm256_storeu_ps(r, _mm256_mul_ps(_mm256_set1_ps(4.0f * PI * PI), _mm256_mul_ps(radius, minor_radius)));
}
