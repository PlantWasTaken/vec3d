#include <vec3d/generate.h>
#include <math.h>
#include <vec3d/constants.h>

#include <m256/m256.h>
#include <immintrin.h>

vec3d vec3d_random_in_sphere(vec3d u) { 
    vec3d out;
    float r = cbrtf(u.x);
    float theta = PI2*u.y;
    float z = 2.0f * u.z - 1.0f;

    float s = sqrtf(1.0f - z*z);

    out.x = r*s*cosf(theta);
    out.y = r*s*sinf(theta);
    out.z = r*z;

    return out;
}

void vec3dx8_random_in_sphere(
    const vec3dx8* restrict u, 
    vec3dx8* restrict r
) {
    __m256 pi2 = _mm256_set1_ps(PI2);
    __m256 two = _mm256_set1_ps(2.0f);
    __m256 one = _mm256_set1_ps(1.0f);

    __m256 ux = _mm256_loadu_ps(u->x);
    __m256 uy = _mm256_loadu_ps(u->y);
    __m256 uz = _mm256_loadu_ps(u->z);

    __m256 radius = rt_mm256_cbrtf_approx(ux);

    __m256 theta = _mm256_mul_ps(pi2, uy);
    __m256 z =  _mm256_sub_ps(_mm256_mul_ps(two, uz), one);
    __m256 zz = _mm256_mul_ps(z, z);

    __m256 s = _mm256_sub_ps(one, zz);
    s = _mm256_sqrt_ps(s);

    //__m256 s_angle = _mm256_sin_ps(theta);
    //__m256 c_angle = _mm256_cos_ps(theta);
    __m256 s_angle = rt_mm256_sinf_approx(theta);
    __m256 c_angle = rt_mm256_cosf_approx(theta);

    __m256 rx = _mm256_mul_ps(_mm256_mul_ps(radius, s), c_angle);
    __m256 ry = _mm256_mul_ps(_mm256_mul_ps(radius, s), s_angle);
    __m256 rz = _mm256_mul_ps(radius, z);

    _mm256_storeu_ps(r->x, rx);
    _mm256_storeu_ps(r->y, ry);
    _mm256_storeu_ps(r->z, rz);
}
