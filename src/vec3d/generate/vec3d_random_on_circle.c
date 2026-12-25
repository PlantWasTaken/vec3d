#include <vec3d/generate.h>
#include <math.h>
#include <rt2constants.h>

#include <vec3d/vector.h>

#include <m256/m256.h>
#include <immintrin.h>

vec3d vec3d_random_on_circle(vec3d normal, vec3d u)
{
    const float theta = PI2 * u.x;

    const float x = cosf(theta);
    const float y = sinf(theta);

    const vec3d helper = fabsf(normal.z) < 0.999f
        ? (vec3d){0.0f, 0.0f, 1.0f}
        : (vec3d){1.0f, 0.0f, 0.0f};

    const vec3d tangent = vec3d_normalize(
        vec3d_cross(helper, normal)
    );

    const vec3d bitangent = vec3d_cross(normal, tangent);

    return (vec3d){
        .x = x * tangent.x + y * bitangent.x,
        .y = x * tangent.y + y * bitangent.y,
        .z = x * tangent.z + y * bitangent.z
    };
}

void vec3dx8_random_on_circle(
    const vec3dx8 *restrict normal,
    const vec3dx8 *restrict u,
    vec3dx8 *restrict r
)
{
    const __m256 zero = _mm256_setzero_ps();
    const __m256 one = _mm256_set1_ps(1.0f);
    const __m256 threshold = _mm256_set1_ps(0.999f);

    const __m256 nz = _mm256_loadu_ps(normal->z);
    const __m256 ux = _mm256_loadu_ps(u->x);

    const __m256 theta = _mm256_mul_ps(
        _mm256_set1_ps(PI2), ux
    );

    const __m256 x = rt_mm256_cosf_approx(theta);
    const __m256 y = rt_mm256_sinf_approx(theta);

    const __m256 abs_nz = _mm256_andnot_ps(
        _mm256_set1_ps(-0.0f), nz
    );

    const __m256 use_z = _mm256_cmp_ps(
        abs_nz, threshold, _CMP_LT_OQ
    );

    vec3dx8 helper;
    _mm256_storeu_ps(helper.x, _mm256_blendv_ps(one, zero, use_z));
    _mm256_storeu_ps(helper.y, zero);
    _mm256_storeu_ps(helper.z, _mm256_blendv_ps(zero, one, use_z));

    vec3dx8 tangent;
    vec3dx8_cross(&helper, normal, &tangent);
    vec3dx8_normalize(&tangent, &tangent);

    vec3dx8 bitangent;
    vec3dx8_cross(normal, &tangent, &bitangent);

    const __m256 tx = _mm256_loadu_ps(tangent.x);
    const __m256 ty = _mm256_loadu_ps(tangent.y);
    const __m256 tz = _mm256_loadu_ps(tangent.z);

    const __m256 bx = _mm256_loadu_ps(bitangent.x);
    const __m256 by = _mm256_loadu_ps(bitangent.y);
    const __m256 bz = _mm256_loadu_ps(bitangent.z);

    _mm256_storeu_ps(r->x,
        _mm256_add_ps(_mm256_mul_ps(x, tx), _mm256_mul_ps(y, bx)));

    _mm256_storeu_ps(r->y,
        _mm256_add_ps(_mm256_mul_ps(x, ty), _mm256_mul_ps(y, by)));

    _mm256_storeu_ps(r->z,
        _mm256_add_ps(_mm256_mul_ps(x, tz), _mm256_mul_ps(y, bz)));
}