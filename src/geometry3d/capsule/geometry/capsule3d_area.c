#include <geometry3d/capsule.h>
#include <vec3d/vec3d.h>
#include <immintrin.h>
#include <rt2constants.h>
#include <math.h>

float capsule3d_area(capsule3d shape) {
    const vec3d ab = vec3d_sub(shape.b, shape.a);
    const float h = sqrtf(vec3d_dot(ab, ab));
    return 2.0f * PI * shape.radius * (2.0f * shape.radius + h);
}

void capsule3dx8_area(const capsule3dx8 *restrict shape, float r[8]) {
    const __m256 ax = _mm256_loadu_ps(shape->a.x);
    const __m256 ay = _mm256_loadu_ps(shape->a.y);
    const __m256 az = _mm256_loadu_ps(shape->a.z);
    const __m256 abx = _mm256_sub_ps(_mm256_loadu_ps(shape->b.x), ax);
    const __m256 aby = _mm256_sub_ps(_mm256_loadu_ps(shape->b.y), ay);
    const __m256 abz = _mm256_sub_ps(_mm256_loadu_ps(shape->b.z), az);
    const __m256 h = _mm256_sqrt_ps(_mm256_add_ps(_mm256_add_ps(_mm256_mul_ps(abx,abx), _mm256_mul_ps(aby,aby)), _mm256_mul_ps(abz,abz)));
    const __m256 radius = _mm256_loadu_ps(shape->radius);
    _mm256_storeu_ps(r, _mm256_mul_ps(_mm256_mul_ps(_mm256_set1_ps(2.0f * PI), radius), _mm256_add_ps(_mm256_mul_ps(_mm256_set1_ps(2.0f), radius), h)));
}
