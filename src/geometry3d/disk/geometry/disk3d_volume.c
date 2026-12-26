#include <geometry3d/disk.h>
#include <immintrin.h>

float disk3d_volume(disk3d shape) {
    (void)shape;
    return 0.0f;
}

void disk3dx8_volume(const disk3dx8 *restrict shape, float r[8]) {
    (void)shape;
    _mm256_storeu_ps(r, _mm256_setzero_ps());
}
