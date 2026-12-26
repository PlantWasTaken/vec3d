#include <geometry3d/rectangle.h>
#include <vec3d/vec3d.h>
#include <immintrin.h>
#include <math.h>

float rectangle3d_area(rectangle3d shape) {
    const float u = sqrtf(vec3d_dot(shape.u_axis, shape.u_axis));
    const float v = sqrtf(vec3d_dot(shape.v_axis, shape.v_axis));
    return 4.0f * u * v;
}

void rectangle3dx8_area(const rectangle3dx8 *restrict shape, float r[8]) {
    const __m256 ux = _mm256_loadu_ps(shape->u_axis.x);
    const __m256 uy = _mm256_loadu_ps(shape->u_axis.y);
    const __m256 uz = _mm256_loadu_ps(shape->u_axis.z);
    const __m256 vx = _mm256_loadu_ps(shape->v_axis.x);
    const __m256 vy = _mm256_loadu_ps(shape->v_axis.y);
    const __m256 vz = _mm256_loadu_ps(shape->v_axis.z);
    const __m256 uu = _mm256_add_ps(_mm256_add_ps(_mm256_mul_ps(ux,ux), _mm256_mul_ps(uy,uy)), _mm256_mul_ps(uz,uz));
    const __m256 vv = _mm256_add_ps(_mm256_add_ps(_mm256_mul_ps(vx,vx), _mm256_mul_ps(vy,vy)), _mm256_mul_ps(vz,vz));
    _mm256_storeu_ps(r, _mm256_mul_ps(_mm256_set1_ps(4.0f), _mm256_mul_ps(_mm256_sqrt_ps(uu), _mm256_sqrt_ps(vv))));
}
