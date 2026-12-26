#include <geometry3d/annulus.h>
#include <immintrin.h>

float annulus3d_volume(annulus3d shape) {
    (void)shape;
    return 0.0f;
}

void annulus3dx8_volume(const annulus3dx8 *restrict shape, float r[8]) {
    (void)shape;
    _mm256_storeu_ps(r, _mm256_setzero_ps());
}
