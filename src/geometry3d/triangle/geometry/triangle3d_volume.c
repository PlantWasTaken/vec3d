#include <geometry3d/triangle.h>
#include <immintrin.h>

float triangle3d_volume(triangle3d shape) { (void)shape; return 0.0f; }
void triangle3dx8_volume(const triangle3dx8 *restrict shape, float r[8]) { (void)shape; _mm256_storeu_ps(r, _mm256_setzero_ps()); }
