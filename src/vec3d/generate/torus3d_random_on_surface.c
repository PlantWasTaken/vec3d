#include <vec3d/generate.h>
#include <rt2constants.h>
#include <m256/m256.h>
#include <m256/trig.h>

#include <immintrin.h>
#include <math.h>

static void torus3d_build_basis(vec3d axis, vec3d *tangent, vec3d *bitangent)
{
    const vec3d helper = (fabsf(axis.z) < 0.999f)
        ? (vec3d){0.0f, 0.0f, 1.0f}
        : (vec3d){0.0f, 1.0f, 0.0f};

    vec3d t = {
        helper.y * axis.z - helper.z * axis.y,
        helper.z * axis.x - helper.x * axis.z,
        helper.x * axis.y - helper.y * axis.x
    };

    const float len = sqrtf(t.x * t.x + t.y * t.y + t.z * t.z);
    const float inv = (len > 0.0f) ? (1.0f / len) : 0.0f;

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

vec3d torus3d_random_on_surface(torus3d torus, vec3d u)
{
    const float theta = PI2 * u.x;
    const float phi = PI2 * u.y;

    const float cos_theta = cosf(theta);
    const float sin_theta = sinf(theta);
    const float cos_phi = cosf(phi);
    const float sin_phi = sinf(phi);

    vec3d tangent;
    vec3d bitangent;
    torus3d_build_basis(torus.axis, &tangent, &bitangent);

    const float ring = torus.radius + torus.minor_radius * cos_phi;
    const float axial = torus.minor_radius * sin_phi;

    return (vec3d){
        torus.center.x + ring * (cos_theta * tangent.x + sin_theta * bitangent.x) + axial * torus.axis.x,
        torus.center.y + ring * (cos_theta * tangent.y + sin_theta * bitangent.y) + axial * torus.axis.y,
        torus.center.z + ring * (cos_theta * tangent.z + sin_theta * bitangent.z) + axial * torus.axis.z
    };
}

void torus3dx8_random_on_surface(
    const torus3dx8 *restrict torus,
    const vec3dx8 *restrict u,
    vec3dx8 *restrict r
)
{
    const __m256 zero = _mm256_setzero_ps();
    const __m256 one = _mm256_set1_ps(1.0f);
    const __m256 threshold = _mm256_set1_ps(0.999f);
    const __m256 two_pi = _mm256_set1_ps(PI2);

    const __m256 ax = _mm256_loadu_ps(torus->axis.x);
    const __m256 ay = _mm256_loadu_ps(torus->axis.y);
    const __m256 az = _mm256_loadu_ps(torus->axis.z);

    const __m256 major = _mm256_loadu_ps(torus->radius);
    const __m256 minor = _mm256_loadu_ps(torus->minor_radius);

    const __m256 ux = _mm256_loadu_ps(u->x);
    const __m256 uy = _mm256_loadu_ps(u->y);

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

    const __m256 theta = _mm256_mul_ps(two_pi, ux);
    const __m256 phi = _mm256_mul_ps(two_pi, uy);

    const __m256 cos_theta = rt_mm256_cosf_approx(theta);
    const __m256 sin_theta = rt_mm256_sinf_approx(theta);
    const __m256 cos_phi = rt_mm256_cosf_approx(phi);
    const __m256 sin_phi = rt_mm256_sinf_approx(phi);

    const __m256 ring = _mm256_add_ps(major, _mm256_mul_ps(minor, cos_phi));
    const __m256 axial = _mm256_mul_ps(minor, sin_phi);

    const __m256 dir_x = _mm256_add_ps(_mm256_mul_ps(cos_theta, tx), _mm256_mul_ps(sin_theta, bx));
    const __m256 dir_y = _mm256_add_ps(_mm256_mul_ps(cos_theta, ty), _mm256_mul_ps(sin_theta, by));
    const __m256 dir_z = _mm256_add_ps(_mm256_mul_ps(cos_theta, tz), _mm256_mul_ps(sin_theta, bz));

    const __m256 cx = _mm256_loadu_ps(torus->center.x);
    const __m256 cy = _mm256_loadu_ps(torus->center.y);
    const __m256 cz = _mm256_loadu_ps(torus->center.z);

    _mm256_storeu_ps(r->x,
        _mm256_add_ps(cx, _mm256_add_ps(_mm256_mul_ps(ring, dir_x), _mm256_mul_ps(axial, ax))));
    _mm256_storeu_ps(r->y,
        _mm256_add_ps(cy, _mm256_add_ps(_mm256_mul_ps(ring, dir_y), _mm256_mul_ps(axial, ay))));
    _mm256_storeu_ps(r->z,
        _mm256_add_ps(cz, _mm256_add_ps(_mm256_mul_ps(ring, dir_z), _mm256_mul_ps(axial, az))));
}
