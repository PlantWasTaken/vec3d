#include <vec3d/generate.h>
#include <rt2constants.h>
#include <m256/m256.h>
#include <m256/trig.h>

#include <immintrin.h>
#include <math.h>

static void capsule3d_build_basis(vec3d axis, vec3d *tangent, vec3d *bitangent)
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

vec3d capsule3d_random_on_surface(capsule3d capsule, vec3d u)
{
    const vec3d ab = {
        capsule.b.x - capsule.a.x,
        capsule.b.y - capsule.a.y,
        capsule.b.z - capsule.a.z
    };

    const float length = sqrtf(ab.x * ab.x + ab.y * ab.y + ab.z * ab.z);
    const float inv_length = (length > 0.0f) ? (1.0f / length) : 0.0f;
    const vec3d axis = {ab.x * inv_length, ab.y * inv_length, ab.z * inv_length};

    const float side_probability = length / (length + 2.0f * capsule.radius);
    const float phi = PI2 * u.z;
    const float cp = cosf(phi);
    const float sp = sinf(phi);

    vec3d tangent;
    vec3d bitangent;
    capsule3d_build_basis(axis, &tangent, &bitangent);

    const vec3d radial = {
        cp * tangent.x + sp * bitangent.x,
        cp * tangent.y + sp * bitangent.y,
        cp * tangent.z + sp * bitangent.z
    };

    if (u.x < side_probability) {
        const float t = u.y * length;

        return (vec3d){
            capsule.a.x + axis.x * t + radial.x * capsule.radius,
            capsule.a.y + axis.y * t + radial.y * capsule.radius,
            capsule.a.z + axis.z * t + radial.z * capsule.radius
        };
    }

    const float cap_u =
        (u.x - side_probability) / (1.0f - side_probability);
    const float sign = (cap_u < 0.5f) ? -1.0f : 1.0f;
    const vec3d center = (sign > 0.0f) ? capsule.b : capsule.a;

    const float z = u.y;
    const float r = sqrtf(fmaxf(0.0f, 1.0f - z * z));

    return (vec3d){
        center.x + capsule.radius * (radial.x * r + axis.x * z * sign),
        center.y + capsule.radius * (radial.y * r + axis.y * z * sign),
        center.z + capsule.radius * (radial.z * r + axis.z * z * sign)
    };
}

void capsule3dx8_random_on_surface(
    const capsule3dx8 *restrict capsule,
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

    const __m256 ax = _mm256_loadu_ps(capsule->a.x);
    const __m256 ay = _mm256_loadu_ps(capsule->a.y);
    const __m256 az = _mm256_loadu_ps(capsule->a.z);

    const __m256 bx = _mm256_loadu_ps(capsule->b.x);
    const __m256 by = _mm256_loadu_ps(capsule->b.y);
    const __m256 bz = _mm256_loadu_ps(capsule->b.z);

    const __m256 radius = _mm256_loadu_ps(capsule->radius);

    const __m256 ux = _mm256_loadu_ps(u->x);
    const __m256 uy = _mm256_loadu_ps(u->y);
    const __m256 uz = _mm256_loadu_ps(u->z);

    const __m256 abx = _mm256_sub_ps(bx, ax);
    const __m256 aby = _mm256_sub_ps(by, ay);
    const __m256 abz = _mm256_sub_ps(bz, az);

    const __m256 length = _mm256_sqrt_ps(
        _mm256_add_ps(
            _mm256_add_ps(_mm256_mul_ps(abx, abx), _mm256_mul_ps(aby, aby)),
            _mm256_mul_ps(abz, abz)
        )
    );
    const __m256 safe_len = _mm256_max_ps(length, _mm256_set1_ps(1e-20f));
    const __m256 inv_len = _mm256_div_ps(one, safe_len);
    const __m256 nonzero_len = _mm256_cmp_ps(length, zero, _CMP_GT_OQ);

    const __m256 axis_x = _mm256_and_ps(_mm256_mul_ps(abx, inv_len), nonzero_len);
    const __m256 axis_y = _mm256_and_ps(_mm256_mul_ps(aby, inv_len), nonzero_len);
    const __m256 axis_z = _mm256_and_ps(_mm256_mul_ps(abz, inv_len), nonzero_len);

    const __m256 abs_az = _mm256_andnot_ps(_mm256_set1_ps(-0.0f), axis_z);
    const __m256 use_z = _mm256_cmp_ps(abs_az, threshold, _CMP_LT_OQ);

    const __m256 hx = zero;
    const __m256 hy = _mm256_blendv_ps(one, zero, use_z);
    const __m256 hz = _mm256_blendv_ps(zero, one, use_z);

    __m256 tx = _mm256_sub_ps(_mm256_mul_ps(hy, axis_z), _mm256_mul_ps(hz, axis_y));
    __m256 ty = _mm256_sub_ps(_mm256_mul_ps(hz, axis_x), _mm256_mul_ps(hx, axis_z));
    __m256 tz = _mm256_sub_ps(_mm256_mul_ps(hx, axis_y), _mm256_mul_ps(hy, axis_x));

    const __m256 t_len = _mm256_sqrt_ps(
        _mm256_add_ps(
            _mm256_add_ps(_mm256_mul_ps(tx, tx), _mm256_mul_ps(ty, ty)),
            _mm256_mul_ps(tz, tz)
        )
    );
    const __m256 t_inv = _mm256_div_ps(one, _mm256_max_ps(t_len, _mm256_set1_ps(1e-20f)));

    tx = _mm256_mul_ps(tx, t_inv);
    ty = _mm256_mul_ps(ty, t_inv);
    tz = _mm256_mul_ps(tz, t_inv);

    const __m256 bitx = _mm256_sub_ps(_mm256_mul_ps(axis_y, tz), _mm256_mul_ps(axis_z, ty));
    const __m256 bity = _mm256_sub_ps(_mm256_mul_ps(axis_z, tx), _mm256_mul_ps(axis_x, tz));
    const __m256 bitz = _mm256_sub_ps(_mm256_mul_ps(axis_x, ty), _mm256_mul_ps(axis_y, tx));

    const __m256 side_probability = _mm256_div_ps(
        length,
        _mm256_add_ps(length, _mm256_mul_ps(two, radius))
    );

    const __m256 phi = _mm256_mul_ps(two_pi, uz);
    const __m256 cp = rt_mm256_cosf_approx(phi);
    const __m256 sp = rt_mm256_sinf_approx(phi);

    const __m256 radial_x = _mm256_add_ps(_mm256_mul_ps(cp, tx), _mm256_mul_ps(sp, bitx));
    const __m256 radial_y = _mm256_add_ps(_mm256_mul_ps(cp, ty), _mm256_mul_ps(sp, bity));
    const __m256 radial_z = _mm256_add_ps(_mm256_mul_ps(cp, tz), _mm256_mul_ps(sp, bitz));

    const __m256 on_side = _mm256_cmp_ps(ux, side_probability, _CMP_LT_OQ);

    const __m256 side_t = _mm256_mul_ps(uy, length);
    const __m256 side_x = _mm256_add_ps(ax, _mm256_add_ps(_mm256_mul_ps(axis_x, side_t), _mm256_mul_ps(radial_x, radius)));
    const __m256 side_y = _mm256_add_ps(ay, _mm256_add_ps(_mm256_mul_ps(axis_y, side_t), _mm256_mul_ps(radial_y, radius)));
    const __m256 side_z = _mm256_add_ps(az, _mm256_add_ps(_mm256_mul_ps(axis_z, side_t), _mm256_mul_ps(radial_z, radius)));

    const __m256 cap_u = _mm256_div_ps(
        _mm256_sub_ps(ux, side_probability),
        _mm256_sub_ps(one, side_probability)
    );
    const __m256 use_b = _mm256_cmp_ps(cap_u, half, _CMP_GE_OQ);
    const __m256 sign = _mm256_blendv_ps(neg_one, one, use_b);

    const __m256 cap_cx = _mm256_blendv_ps(ax, bx, use_b);
    const __m256 cap_cy = _mm256_blendv_ps(ay, by, use_b);
    const __m256 cap_cz = _mm256_blendv_ps(az, bz, use_b);

    const __m256 z = uy;
    const __m256 rr = _mm256_sqrt_ps(_mm256_max_ps(zero, _mm256_sub_ps(one, _mm256_mul_ps(z, z))));

    const __m256 cap_x = _mm256_add_ps(
        cap_cx,
        _mm256_mul_ps(radius,
            _mm256_add_ps(_mm256_mul_ps(radial_x, rr), _mm256_mul_ps(axis_x, _mm256_mul_ps(z, sign))))
    );
    const __m256 cap_y = _mm256_add_ps(
        cap_cy,
        _mm256_mul_ps(radius,
            _mm256_add_ps(_mm256_mul_ps(radial_y, rr), _mm256_mul_ps(axis_y, _mm256_mul_ps(z, sign))))
    );
    const __m256 cap_z = _mm256_add_ps(
        cap_cz,
        _mm256_mul_ps(radius,
            _mm256_add_ps(_mm256_mul_ps(radial_z, rr), _mm256_mul_ps(axis_z, _mm256_mul_ps(z, sign))))
    );

    _mm256_storeu_ps(r->x, _mm256_blendv_ps(cap_x, side_x, on_side));
    _mm256_storeu_ps(r->y, _mm256_blendv_ps(cap_y, side_y, on_side));
    _mm256_storeu_ps(r->z, _mm256_blendv_ps(cap_z, side_z, on_side));
}
