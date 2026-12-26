#include <vec3d/generate.h>
#include <rt2constants.h>
#include <m256/m256.h>
#include <m256/trig.h>

#include <immintrin.h>
#include <math.h>

static void cylinder3d_build_basis(vec3d axis, vec3d *tangent, vec3d *bitangent)
{
    const vec3d helper = (fabsf(axis.z) < 0.999f)
        ? (vec3d){0.0f, 0.0f, 1.0f}
        : (vec3d){0.0f, 1.0f, 0.0f};

    vec3d t = {
        helper.y * axis.z - helper.z * axis.y,
        helper.z * axis.x - helper.x * axis.z,
        helper.x * axis.y - helper.y * axis.x
    };

    const float length = sqrtf(t.x * t.x + t.y * t.y + t.z * t.z);
    const float inv = (length > 0.0f) ? (1.0f / length) : 0.0f;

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

vec3d cylinder3d_random_on_surface(cylinder3d cylinder, vec3d u)
{
    const float side_probability = cylinder.height / (cylinder.height + 2.0f * cylinder.radius);
    const float theta = PI2 * u.y;
    const float cp = cosf(theta);
    const float sp = sinf(theta);

    vec3d tangent;
    vec3d bitangent;
    cylinder3d_build_basis(cylinder.axis, &tangent, &bitangent);

    if (u.x < side_probability) {
        const float axial = cylinder.height * (u.z - 0.5f);

        return (vec3d){
            cylinder.center.x + cylinder.radius * (cp * tangent.x + sp * bitangent.x) + axial * cylinder.axis.x,
            cylinder.center.y + cylinder.radius * (cp * tangent.y + sp * bitangent.y) + axial * cylinder.axis.y,
            cylinder.center.z + cylinder.radius * (cp * tangent.z + sp * bitangent.z) + axial * cylinder.axis.z
        };
    }

    const float cap_u = (u.x - side_probability) / (1.0f - side_probability);
    const float sign = (cap_u < 0.5f) ? -1.0f : 1.0f;
    const float radial = cylinder.radius * sqrtf(u.z);
    const float axial = sign * cylinder.height * 0.5f;

    return (vec3d){
        cylinder.center.x + radial * (cp * tangent.x + sp * bitangent.x) + axial * cylinder.axis.x,
        cylinder.center.y + radial * (cp * tangent.y + sp * bitangent.y) + axial * cylinder.axis.y,
        cylinder.center.z + radial * (cp * tangent.z + sp * bitangent.z) + axial * cylinder.axis.z
    };
}

void cylinder3dx8_random_on_surface(
    const cylinder3dx8 *restrict cylinder,
    const vec3dx8 *restrict u,
    vec3dx8 *restrict r
)
{
    const __m256 zero = _mm256_setzero_ps();
    const __m256 one = _mm256_set1_ps(1.0f);
    const __m256 half = _mm256_set1_ps(0.5f);
    const __m256 neg_one = _mm256_set1_ps(-1.0f);
    const __m256 threshold = _mm256_set1_ps(0.999f);
    const __m256 two_pi = _mm256_set1_ps(PI2);
    const __m256 two = _mm256_set1_ps(2.0f);

    const __m256 ax = _mm256_loadu_ps(cylinder->axis.x);
    const __m256 ay = _mm256_loadu_ps(cylinder->axis.y);
    const __m256 az = _mm256_loadu_ps(cylinder->axis.z);

    const __m256 radius = _mm256_loadu_ps(cylinder->radius);
    const __m256 height = _mm256_loadu_ps(cylinder->height);

    const __m256 ux = _mm256_loadu_ps(u->x);
    const __m256 uy = _mm256_loadu_ps(u->y);
    const __m256 uz = _mm256_loadu_ps(u->z);

    const __m256 abs_az = _mm256_andnot_ps(_mm256_set1_ps(-0.0f), az);
    const __m256 use_z = _mm256_cmp_ps(abs_az, threshold, _CMP_LT_OQ);

    const __m256 hx = zero;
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

    const __m256 side_probability = _mm256_div_ps(
        height,
        _mm256_add_ps(height, _mm256_mul_ps(two, radius))
    );

    const __m256 theta = _mm256_mul_ps(two_pi, uy);
    const __m256 cp = rt_mm256_cosf_approx(theta);
    const __m256 sp = rt_mm256_sinf_approx(theta);

    const __m256 dir_x = _mm256_add_ps(_mm256_mul_ps(cp, tx), _mm256_mul_ps(sp, bx));
    const __m256 dir_y = _mm256_add_ps(_mm256_mul_ps(cp, ty), _mm256_mul_ps(sp, by));
    const __m256 dir_z = _mm256_add_ps(_mm256_mul_ps(cp, tz), _mm256_mul_ps(sp, bz));

    const __m256 on_side = _mm256_cmp_ps(ux, side_probability, _CMP_LT_OQ);
    const __m256 cap_u = _mm256_div_ps(
        _mm256_sub_ps(ux, side_probability),
        _mm256_sub_ps(one, side_probability)
    );
    const __m256 cap_sign = _mm256_blendv_ps(
        one,
        neg_one,
        _mm256_cmp_ps(cap_u, half, _CMP_LT_OQ)
    );

    const __m256 side_axial = _mm256_mul_ps(height, _mm256_sub_ps(uz, half));
    const __m256 cap_axial = _mm256_mul_ps(cap_sign, _mm256_mul_ps(height, half));
    const __m256 axial = _mm256_blendv_ps(cap_axial, side_axial, on_side);

    const __m256 side_radial = radius;
    const __m256 cap_radial = _mm256_mul_ps(radius, _mm256_sqrt_ps(uz));
    const __m256 radial = _mm256_blendv_ps(cap_radial, side_radial, on_side);

    const __m256 cx = _mm256_loadu_ps(cylinder->center.x);
    const __m256 cy = _mm256_loadu_ps(cylinder->center.y);
    const __m256 cz = _mm256_loadu_ps(cylinder->center.z);

    _mm256_storeu_ps(r->x,
        _mm256_add_ps(cx, _mm256_add_ps(_mm256_mul_ps(radial, dir_x), _mm256_mul_ps(axial, ax))));
    _mm256_storeu_ps(r->y,
        _mm256_add_ps(cy, _mm256_add_ps(_mm256_mul_ps(radial, dir_y), _mm256_mul_ps(axial, ay))));
    _mm256_storeu_ps(r->z,
        _mm256_add_ps(cz, _mm256_add_ps(_mm256_mul_ps(radial, dir_z), _mm256_mul_ps(axial, az))));
}
