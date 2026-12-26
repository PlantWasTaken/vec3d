#include <geometry3d/triangle.h>
#include <vec3d/vec3d.h>
#include <immintrin.h>
#include <math.h>

float triangle3d_area(triangle3d shape) {
    const vec3d ab = vec3d_sub(shape.b, shape.a);
    const vec3d ac = vec3d_sub(shape.c, shape.a);
    const vec3d cross = vec3d_cross(ab, ac);
    return 0.5f * sqrtf(vec3d_dot(cross, cross));
}

void triangle3dx8_area(const triangle3dx8 *restrict shape, float r[8]) {
    const __m256 ax = _mm256_loadu_ps(shape->a.x);
    const __m256 ay = _mm256_loadu_ps(shape->a.y);
    const __m256 az = _mm256_loadu_ps(shape->a.z);
    const __m256 abx = _mm256_sub_ps(_mm256_loadu_ps(shape->b.x), ax);
    const __m256 aby = _mm256_sub_ps(_mm256_loadu_ps(shape->b.y), ay);
    const __m256 abz = _mm256_sub_ps(_mm256_loadu_ps(shape->b.z), az);
    const __m256 acx = _mm256_sub_ps(_mm256_loadu_ps(shape->c.x), ax);
    const __m256 acy = _mm256_sub_ps(_mm256_loadu_ps(shape->c.y), ay);
    const __m256 acz = _mm256_sub_ps(_mm256_loadu_ps(shape->c.z), az);

    const __m256 cx = _mm256_sub_ps(_mm256_mul_ps(aby, acz), _mm256_mul_ps(abz, acy));
    const __m256 cy = _mm256_sub_ps(_mm256_mul_ps(abz, acx), _mm256_mul_ps(abx, acz));
    const __m256 cz = _mm256_sub_ps(_mm256_mul_ps(abx, acy), _mm256_mul_ps(aby, acx));

    const __m256 len_sq = _mm256_add_ps(_mm256_add_ps(_mm256_mul_ps(cx,cx), _mm256_mul_ps(cy,cy)), _mm256_mul_ps(cz,cz));
    _mm256_storeu_ps(r, _mm256_mul_ps(_mm256_set1_ps(0.5f), _mm256_sqrt_ps(len_sq)));
}
