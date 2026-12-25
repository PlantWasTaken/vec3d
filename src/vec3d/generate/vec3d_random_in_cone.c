#include <vec3d/generate.h>
#include <math.h>
#include <rt2constants.h>

#include <vec3d/vector.h>

#include <m256/m256.h>
#include <immintrin.h>

vec3d vec3d_random_in_cone(vec3d axis, float angle, vec3d u)
{
    const float cos_theta = 1.0f - u.x * (1.0f - cosf(angle));
    const float sin_theta = sqrtf(1.0f - cos_theta * cos_theta);
    const float phi = PI2 * u.y;

    const vec3d helper = fabsf(axis.z) < 0.999f
        ? (vec3d){0.0f, 0.0f, 1.0f}
        : (vec3d){1.0f, 0.0f, 0.0f};

    const vec3d tangent = vec3d_normalize(vec3d_cross(helper, axis));
    const vec3d bitangent = vec3d_cross(axis, tangent);

    return (vec3d){
        .x = sin_theta * cosf(phi) * tangent.x
           + sin_theta * sinf(phi) * bitangent.x
           + cos_theta * axis.x,

        .y = sin_theta * cosf(phi) * tangent.y
           + sin_theta * sinf(phi) * bitangent.y
           + cos_theta * axis.y,

        .z = sin_theta * cosf(phi) * tangent.z
           + sin_theta * sinf(phi) * bitangent.z
           + cos_theta * axis.z
    };
}

void vec3dx8_random_in_cone(
    const vec3dx8 *restrict axis,
    float angle,
    const vec3dx8 *restrict u,
    vec3dx8 *restrict r
)
{
    const __m256 zero = _mm256_setzero_ps();
    const __m256 one = _mm256_set1_ps(1.0f);
    const __m256 two = _mm256_set1_ps(2.0f);
    const __m256 threshold = _mm256_set1_ps(0.999f);

    const __m256 ax = _mm256_loadu_ps(axis->x);
    const __m256 ay = _mm256_loadu_ps(axis->y);
    const __m256 az = _mm256_loadu_ps(axis->z);

    const __m256 ux = _mm256_loadu_ps(u->x);
    const __m256 uy = _mm256_loadu_ps(u->y);

    const float cos_angle_scalar = cosf(angle);
    const __m256 cos_angle = _mm256_set1_ps(cos_angle_scalar);

    const __m256 cos_theta = _mm256_sub_ps(
        one,
        _mm256_mul_ps(
            ux,
            _mm256_sub_ps(one, cos_angle)
        )
    );

    const __m256 sin_theta = _mm256_sqrt_ps(
        _mm256_sub_ps(one, _mm256_mul_ps(cos_theta, cos_theta))
    );

    const __m256 phi = _mm256_mul_ps(
        _mm256_set1_ps(PI2),
        uy
    );

    const __m256 cos_phi = rt_mm256_cosf_approx(phi);
    const __m256 sin_phi = rt_mm256_sinf_approx(phi);

    const __m256 abs_az = _mm256_andnot_ps(
        _mm256_set1_ps(-0.0f),
        az
    );

    const __m256 use_z = _mm256_cmp_ps(
        abs_az, threshold, _CMP_LT_OQ
    );

    vec3dx8 helper;
    _mm256_storeu_ps(helper.x, _mm256_blendv_ps(one, zero, use_z));
    _mm256_storeu_ps(helper.y, zero);
    _mm256_storeu_ps(helper.z, _mm256_blendv_ps(zero, one, use_z));

    vec3dx8 tangent;
    vec3dx8_cross(&helper, axis, &tangent);
    vec3dx8_normalize(&tangent, &tangent);

    vec3dx8 bitangent;
    vec3dx8_cross(axis, &tangent, &bitangent);

    const __m256 tx = _mm256_loadu_ps(tangent.x);
    const __m256 ty = _mm256_loadu_ps(tangent.y);
    const __m256 tz = _mm256_loadu_ps(tangent.z);

    const __m256 bx = _mm256_loadu_ps(bitangent.x);
    const __m256 by = _mm256_loadu_ps(bitangent.y);
    const __m256 bz = _mm256_loadu_ps(bitangent.z);

    const __m256 x = _mm256_mul_ps(sin_theta, cos_phi);
    const __m256 y = _mm256_mul_ps(sin_theta, sin_phi);

    _mm256_storeu_ps(r->x,
        _mm256_add_ps(
            _mm256_add_ps(_mm256_mul_ps(x, tx), _mm256_mul_ps(y, bx)),
            _mm256_mul_ps(cos_theta, ax)
        )
    );

    _mm256_storeu_ps(r->y,
        _mm256_add_ps(
            _mm256_add_ps(_mm256_mul_ps(x, ty), _mm256_mul_ps(y, by)),
            _mm256_mul_ps(cos_theta, ay)
        )
    );

    _mm256_storeu_ps(r->z,
        _mm256_add_ps(
            _mm256_add_ps(_mm256_mul_ps(x, tz), _mm256_mul_ps(y, bz)),
            _mm256_mul_ps(cos_theta, az)
        )
    );

    (void)two;
    (void)zero;
}