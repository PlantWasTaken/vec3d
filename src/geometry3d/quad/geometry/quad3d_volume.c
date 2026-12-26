#include <geometry3d/quad.h>
#include <immintrin.h>

float quad3d_volume(quad3d shape) { (void)shape; return 0.0f; }
void quad3dx8_volume(const quad3dx8 *restrict shape, float r[8]) { (void)shape; _mm256_storeu_ps(r, _mm256_setzero_ps()); }
