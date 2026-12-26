#include <geometry3d/annulus.h>
#include <immintrin.h>
#include <rt2constants.h>

float annulus3d_area(annulus3d shape) {
    return PI * (shape.outer_radius * shape.outer_radius - shape.inner_radius * shape.inner_radius);
}

void annulus3dx8_area(const annulus3dx8 *restrict shape, float r[8]) {
    const __m256 inner = _mm256_loadu_ps(shape->inner_radius);
    const __m256 outer = _mm256_loadu_ps(shape->outer_radius);
    const __m256 area = _mm256_mul_ps(
        _mm256_set1_ps(PI),
        _mm256_sub_ps(_mm256_mul_ps(outer, outer), _mm256_mul_ps(inner, inner))
    );
    _mm256_storeu_ps(r, area);
}
