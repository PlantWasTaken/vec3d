#include <vec3d/generate.h>
#include <vec3d/vector.h>
#include <vec3d/constants.h>

#include <m256/m256.h>
#include <immintrin.h>

#include <math.h>


#define CONE_BASIS_THRESHOLD 0.999f

vec3d vec3d_random_on_cone(
    vec3d center,
    vec3d axis,
    float radius,
    float height,
    vec3d u
)
{
    const float slant = sqrtf(radius * radius + height * height);
    const float side_probability = slant / (slant + radius);

    const float theta = PI2 * u.y;
    const float t = sqrtf(u.z);

    const vec3d helper = (fabsf(axis.z) < CONE_BASIS_THRESHOLD)
        ? (vec3d){0.0f, 0.0f, 1.0f}
        : (vec3d){0.0f, 1.0f, 0.0f};

    vec3d tangent = {
        helper.y * axis.z - helper.z * axis.y,
        helper.z * axis.x - helper.x * axis.z,
        helper.x * axis.y - helper.y * axis.x
    };

    const float inv_length = 1.0f / sqrtf(
        tangent.x * tangent.x +
        tangent.y * tangent.y +
        tangent.z * tangent.z
    );

    tangent.x *= inv_length;
    tangent.y *= inv_length;
    tangent.z *= inv_length;

    const vec3d bitangent = {
        axis.y * tangent.z - axis.z * tangent.y,
        axis.z * tangent.x - axis.x * tangent.z,
        axis.x * tangent.y - axis.y * tangent.x
    };

    const float cosine = cosf(theta);
    const float sine = sinf(theta);

    const vec3d direction = {
        cosine * tangent.x + sine * bitangent.x,
        cosine * tangent.y + sine * bitangent.y,
        cosine * tangent.z + sine * bitangent.z
    };

    const int on_side = u.x < side_probability;

    const float radial = radius * t;
    const float axial = on_side ? height * (1.0f - t) : 0.0f;

    return (vec3d){
        center.x + radial * direction.x + axial * axis.x,
        center.y + radial * direction.y + axial * axis.y,
        center.z + radial * direction.z + axial * axis.z
    };
}

void vec3dx8_random_on_cone(
    const vec3dx8 *restrict center,
    const vec3dx8 *restrict axis,
    float radius,
    float height,
    const vec3dx8 *restrict u,
    vec3dx8 *restrict r
)
{
    const __m256 zero = _mm256_setzero_ps();
    const __m256 one = _mm256_set1_ps(1.0f);
    const __m256 threshold = _mm256_set1_ps(CONE_BASIS_THRESHOLD);
    const __m256 two_pi = _mm256_set1_ps(PI2);
    const __m256 radius_v = _mm256_set1_ps(radius);
    const __m256 height_v = _mm256_set1_ps(height);

    const float slant_scalar = sqrtf(
        radius * radius + height * height
    );

    const __m256 side_probability = _mm256_set1_ps(
        slant_scalar / (slant_scalar + radius)
    );

    const __m256 ux = _mm256_loadu_ps(u->x);
    const __m256 uy = _mm256_loadu_ps(u->y);
    const __m256 uz = _mm256_loadu_ps(u->z);

    const __m256 side_mask = _mm256_cmp_ps(
        ux,
        side_probability,
        _CMP_LT_OQ
    );

    const __m256 theta = _mm256_mul_ps(uy, two_pi);
    const __m256 sine = rt_mm256_sinf_approx(theta);
    const __m256 cosine = rt_mm256_cosf_approx(theta);

    const __m256 t = _mm256_sqrt_ps(uz);
    const __m256 radial = _mm256_mul_ps(radius_v, t);

    const __m256 axis_x = _mm256_loadu_ps(axis->x);
    const __m256 axis_y = _mm256_loadu_ps(axis->y);
    const __m256 axis_z = _mm256_loadu_ps(axis->z);

    const __m256 abs_axis_z = _mm256_andnot_ps(
        _mm256_set1_ps(-0.0f),
        axis_z
    );

    const __m256 regular_mask = _mm256_cmp_ps(
        abs_axis_z,
        threshold,
        _CMP_LT_OQ
    );

    /* helper = (0, 0, 1), or (0, 1, 0) near the Z axis. */
    const __m256 helper_y = _mm256_andnot_ps(regular_mask, one);
    const __m256 helper_z = _mm256_and_ps(regular_mask, one);

    /* tangent = normalize(cross(helper, axis)). */
    __m256 tangent_x = _mm256_mul_ps(helper_y, axis_z);

    __m256 tangent_y = _mm256_mul_ps(helper_z, axis_x);

    __m256 tangent_z = _mm256_sub_ps(
        zero,
        _mm256_mul_ps(helper_y, axis_x)
    );

    const __m256 tangent_length_sq = _mm256_add_ps(
        _mm256_add_ps(
            _mm256_mul_ps(tangent_x, tangent_x),
            _mm256_mul_ps(tangent_y, tangent_y)
        ),
        _mm256_mul_ps(tangent_z, tangent_z)
    );

    const __m256 inv_tangent_length = _mm256_div_ps(
        one,
        _mm256_sqrt_ps(tangent_length_sq)
    );

    tangent_x = _mm256_mul_ps(tangent_x, inv_tangent_length);
    tangent_y = _mm256_mul_ps(tangent_y, inv_tangent_length);
    tangent_z = _mm256_mul_ps(tangent_z, inv_tangent_length);

    /* bitangent = cross(axis, tangent). */
    const __m256 bitangent_x = _mm256_sub_ps(
        _mm256_mul_ps(axis_y, tangent_z),
        _mm256_mul_ps(axis_z, tangent_y)
    );

    const __m256 bitangent_y = _mm256_sub_ps(
        _mm256_mul_ps(axis_z, tangent_x),
        _mm256_mul_ps(axis_x, tangent_z)
    );

    const __m256 bitangent_z = _mm256_sub_ps(
        _mm256_mul_ps(axis_x, tangent_y),
        _mm256_mul_ps(axis_y, tangent_x)
    );

    /* direction = cos(theta)*tangent + sin(theta)*bitangent. */
    const __m256 direction_x = _mm256_add_ps(
        _mm256_mul_ps(cosine, tangent_x),
        _mm256_mul_ps(sine, bitangent_x)
    );

    const __m256 direction_y = _mm256_add_ps(
        _mm256_mul_ps(cosine, tangent_y),
        _mm256_mul_ps(sine, bitangent_y)
    );

    const __m256 direction_z = _mm256_add_ps(
        _mm256_mul_ps(cosine, tangent_z),
        _mm256_mul_ps(sine, bitangent_z)
    );

    /* Only curved-side samples receive an axial offset. */
    const __m256 axial = _mm256_and_ps(
        side_mask,
        _mm256_mul_ps(
            height_v,
            _mm256_sub_ps(one, t)
        )
    );

    const __m256 result_x = _mm256_add_ps(
        _mm256_add_ps(
            _mm256_loadu_ps(center->x),
            _mm256_mul_ps(radial, direction_x)
        ),
        _mm256_mul_ps(axial, axis_x)
    );

    const __m256 result_y = _mm256_add_ps(
        _mm256_add_ps(
            _mm256_loadu_ps(center->y),
            _mm256_mul_ps(radial, direction_y)
        ),
        _mm256_mul_ps(axial, axis_y)
    );

    const __m256 result_z = _mm256_add_ps(
        _mm256_add_ps(
            _mm256_loadu_ps(center->z),
            _mm256_mul_ps(radial, direction_z)
        ),
        _mm256_mul_ps(axial, axis_z)
    );

    _mm256_storeu_ps(r->x, result_x);
    _mm256_storeu_ps(r->y, result_y);
    _mm256_storeu_ps(r->z, result_z);
}