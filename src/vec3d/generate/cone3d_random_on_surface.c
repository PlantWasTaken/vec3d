#include <vec3d/generate.h>
#include <rt2constants.h>
#include <m256/m256.h>
#include <immintrin.h>
#include <math.h>

#define CONE_BASIS_THRESHOLD 0.999f

static void cone3d_build_basis(vec3d axis, vec3d *tangent, vec3d *bitangent)
{
    const vec3d helper = (fabsf(axis.z) < CONE_BASIS_THRESHOLD)
        ? (vec3d){0.0f, 0.0f, 1.0f}
        : (vec3d){0.0f, 1.0f, 0.0f};

    vec3d t = {
        helper.y * axis.z - helper.z * axis.y,
        helper.z * axis.x - helper.x * axis.z,
        helper.x * axis.y - helper.y * axis.x
    };

    const float inv = 1.0f / sqrtf(t.x * t.x + t.y * t.y + t.z * t.z);
    t.x *= inv;
    t.y *= inv;
    t.z *= inv;

    *tangent = t;
    *bitangent = (vec3d){
        axis.y * t.z - axis.z * t.y,
        axis.z * t.x - axis.x * t.z,
        axis.x * t.y - axis.y * t.x
    };
}

vec3d cone3d_random_on_surface(cone3d cone, vec3d u)
{
    const float slant = sqrtf(cone.radius * cone.radius + cone.height * cone.height);
    const float side_probability = slant / (slant + cone.radius);

    const float theta = PI2 * u.y;
    const float t = sqrtf(u.z);

    vec3d tangent;
    vec3d bitangent;
    cone3d_build_basis(cone.axis, &tangent, &bitangent);

    const float cosine = cosf(theta);
    const float sine = sinf(theta);

    const vec3d direction = {
        cosine * tangent.x + sine * bitangent.x,
        cosine * tangent.y + sine * bitangent.y,
        cosine * tangent.z + sine * bitangent.z
    };

    const int on_side = u.x < side_probability;
    const float radial = cone.radius * t;
    const float axial = on_side ? cone.height * (1.0f - t) : 0.0f;

    return (vec3d){
        cone.center.x + radial * direction.x + axial * cone.axis.x,
        cone.center.y + radial * direction.y + axial * cone.axis.y,
        cone.center.z + radial * direction.z + axial * cone.axis.z
    };
}

void cone3dx8_random_on_surface(
    const cone3dx8 *restrict cone,
    const vec3dx8 *restrict u,
    vec3dx8 *restrict r
)
{
    const __m256 zero = _mm256_setzero_ps();
    const __m256 one = _mm256_set1_ps(1.0f);
    const __m256 threshold = _mm256_set1_ps(CONE_BASIS_THRESHOLD);
    const __m256 two_pi = _mm256_set1_ps(PI2);

    const __m256 ax = _mm256_loadu_ps(cone->axis.x);
    const __m256 ay = _mm256_loadu_ps(cone->axis.y);
    const __m256 az = _mm256_loadu_ps(cone->axis.z);

    const __m256 radius = _mm256_loadu_ps(cone->radius);
    const __m256 height = _mm256_loadu_ps(cone->height);

    const __m256 ux = _mm256_loadu_ps(u->x);
    const __m256 uy = _mm256_loadu_ps(u->y);
    const __m256 uz = _mm256_loadu_ps(u->z);

    const __m256 abs_az = _mm256_andnot_ps(_mm256_set1_ps(-0.0f), az);
    const __m256 use_z = _mm256_cmp_ps(abs_az, threshold, _CMP_LT_OQ);

    const __m256 hx = _mm256_blendv_ps(zero, zero, use_z);
    const __m256 hy = _mm256_blendv_ps(one, zero, use_z);
    const __m256 hz = _mm256_blendv_ps(zero, one, use_z);

    __m256 tx = _mm256_sub_ps(_mm256_mul_ps(hy, az), _mm256_mul_ps(hz, ay));
    __m256 ty = _mm256_sub_ps(_mm256_mul_ps(hz, ax), _mm256_mul_ps(hx, az));
    __m256 tz = _mm256_sub_ps(_mm256_mul_ps(hx, ay), _mm256_mul_ps(hy, ax));

    const __m256 t_len = _mm256_sqrt_ps(
        _mm256_add_ps(
            _mm256_add_ps(_mm256_mul_ps(tx, tx), _mm256_mul_ps(ty, ty)),
            _mm256_mul_ps(tz, tz)
        )
    );
    const __m256 t_inv = _mm256_div_ps(one, t_len);

    tx = _mm256_mul_ps(tx, t_inv);
    ty = _mm256_mul_ps(ty, t_inv);
    tz = _mm256_mul_ps(tz, t_inv);

    const __m256 bx = _mm256_sub_ps(_mm256_mul_ps(ay, tz), _mm256_mul_ps(az, ty));
    const __m256 by = _mm256_sub_ps(_mm256_mul_ps(az, tx), _mm256_mul_ps(ax, tz));
    const __m256 bz = _mm256_sub_ps(_mm256_mul_ps(ax, ty), _mm256_mul_ps(ay, tx));

    const __m256 slant = _mm256_sqrt_ps(
        _mm256_add_ps(_mm256_mul_ps(radius, radius), _mm256_mul_ps(height, height))
    );
    const __m256 side_probability = _mm256_div_ps(slant, _mm256_add_ps(slant, radius));

    const __m256 theta = _mm256_mul_ps(two_pi, uy);
    const __m256 t = _mm256_sqrt_ps(uz);
    const __m256 cosine = rt_mm256_cosf_approx(theta);
    const __m256 sine = rt_mm256_sinf_approx(theta);

    const __m256 dir_x = _mm256_add_ps(_mm256_mul_ps(cosine, tx), _mm256_mul_ps(sine, bx));
    const __m256 dir_y = _mm256_add_ps(_mm256_mul_ps(cosine, ty), _mm256_mul_ps(sine, by));
    const __m256 dir_z = _mm256_add_ps(_mm256_mul_ps(cosine, tz), _mm256_mul_ps(sine, bz));

    const __m256 on_side = _mm256_cmp_ps(ux, side_probability, _CMP_LT_OQ);
    const __m256 radial = _mm256_mul_ps(radius, t);
    const __m256 axial_side = _mm256_mul_ps(height, _mm256_sub_ps(one, t));
    const __m256 axial = _mm256_blendv_ps(zero, axial_side, on_side);

    const __m256 cx = _mm256_loadu_ps(cone->center.x);
    const __m256 cy = _mm256_loadu_ps(cone->center.y);
    const __m256 cz = _mm256_loadu_ps(cone->center.z);

    _mm256_storeu_ps(r->x,
        _mm256_add_ps(cx, _mm256_add_ps(_mm256_mul_ps(radial, dir_x), _mm256_mul_ps(axial, ax))));
    _mm256_storeu_ps(r->y,
        _mm256_add_ps(cy, _mm256_add_ps(_mm256_mul_ps(radial, dir_y), _mm256_mul_ps(axial, ay))));
    _mm256_storeu_ps(r->z,
        _mm256_add_ps(cz, _mm256_add_ps(_mm256_mul_ps(radial, dir_z), _mm256_mul_ps(axial, az))));
}
