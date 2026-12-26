#include <geometry3d/rectangle.h>
#include <immintrin.h>

float rectangle3d_volume(rectangle3d shape) { (void)shape; return 0.0f; }
void rectangle3dx8_volume(const rectangle3dx8 *restrict shape, float r[8]) { (void)shape; _mm256_storeu_ps(r, _mm256_setzero_ps()); }
