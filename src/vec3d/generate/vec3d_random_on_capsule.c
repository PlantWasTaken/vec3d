#include <vec3d/generate.h>
#include <vec3d/vector.h>
#include <vec3d/constants.h>

#include <m256/m256.h>
#include <immintrin.h>

vec3d vec3d_random_on_capsule(vec3d a, vec3d b, float radius, vec3d u)
{
    const float dx = b.x - a.x;
    const float dy = b.y - a.y;
    const float dz = b.z - a.z;

    const float length = sqrtf(dx * dx + dy * dy + dz * dz);

    const float inv_length = (length > 0.0f) ? 1.0f / length : 0.0f;

    const vec3d axis = {
        dx * inv_length,
        dy * inv_length,
        dz * inv_length
    };

    const float side_probability = length / (length + 2.0f * radius);
    const float phi = PI2 * u.z;

    const float cp = cosf(phi);
    const float sp = sinf(phi);

    // Construct an orthonormal basis around the capsule axis.
    const vec3d helper = (fabsf(axis.z) < 0.999f)
        ? (vec3d){0.0f, 0.0f, 1.0f}
        : (vec3d){0.0f, 1.0f, 0.0f};

    vec3d tangent = {
        helper.y * axis.z - helper.z * axis.y,
        helper.z * axis.x - helper.x * axis.z,
        helper.x * axis.y - helper.y * axis.x
    };

    const float tangent_length = sqrtf(
        tangent.x * tangent.x +
        tangent.y * tangent.y +
        tangent.z * tangent.z
    );

    tangent.x /= tangent_length;
    tangent.y /= tangent_length;
    tangent.z /= tangent_length;

    const vec3d bitangent = {
        axis.y * tangent.z - axis.z * tangent.y,
        axis.z * tangent.x - axis.x * tangent.z,
        axis.x * tangent.y - axis.y * tangent.x
    };

    const vec3d radial = {
        cp * tangent.x + sp * bitangent.x,
        cp * tangent.y + sp * bitangent.y,
        cp * tangent.z + sp * bitangent.z
    };

    if (u.x < side_probability)
    {
        // Cylindrical side.
        const float t = u.y * length;

        return (vec3d){
            a.x + axis.x * t + radial.x * radius,
            a.y + axis.y * t + radial.y * radius,
            a.z + axis.z * t + radial.z * radius
        };
    }

    // Hemispherical caps.
    const float cap_u =
        (u.x - side_probability) / (1.0f - side_probability);

    const float sign = (cap_u < 0.5f) ? -1.0f : 1.0f;
    const vec3d center = (sign > 0.0f) ? b : a;

    const float z = u.y;
    const float r = sqrtf(fmaxf(0.0f, 1.0f - z * z));

    return (vec3d){
        center.x + radius * (radial.x * r + axis.x * z * sign),
        center.y + radius * (radial.y * r + axis.y * z * sign),
        center.z + radius * (radial.z * r + axis.z * z * sign)
    };
}

void vec3dx8_random_on_capsule(
    const vec3dx8 *restrict a,
    const vec3dx8 *restrict b,
    float radius,
    const vec3dx8 *restrict u,
    vec3dx8 *restrict r)
{
    const __m256 zero = _mm256_setzero_ps();
    const __m256 one = _mm256_set1_ps(1.0f);
    const __m256 half = _mm256_set1_ps(0.5f);
    const __m256 two = _mm256_set1_ps(2.0f);
    const __m256 pi2 = _mm256_set1_ps(PI2);
    const __m256 rad = _mm256_set1_ps(radius);

    const __m256 ax = _mm256_loadu_ps(a->x);
    const __m256 ay = _mm256_loadu_ps(a->y);
    const __m256 az = _mm256_loadu_ps(a->z);

    const __m256 bx = _mm256_loadu_ps(b->x);
    const __m256 by = _mm256_loadu_ps(b->y);
    const __m256 bz = _mm256_loadu_ps(b->z);

    const __m256 ux = _mm256_loadu_ps(u->x);
    const __m256 uy = _mm256_loadu_ps(u->y);
    const __m256 uz = _mm256_loadu_ps(u->z);

    // Capsule axis.
    const __m256 dx = _mm256_sub_ps(bx, ax);
    const __m256 dy = _mm256_sub_ps(by, ay);
    const __m256 dz = _mm256_sub_ps(bz, az);

    const __m256 length_sq = _mm256_add_ps(
        _mm256_add_ps(
            _mm256_mul_ps(dx, dx),
            _mm256_mul_ps(dy, dy)),
        _mm256_mul_ps(dz, dz));

    const __m256 length = _mm256_sqrt_ps(length_sq);

    const __m256 safe_length = _mm256_blendv_ps(
        one, length, _mm256_cmp_ps(length, zero, _CMP_GT_OQ));

    const __m256 inv_length = _mm256_div_ps(one, safe_length);

    const __m256 nx = _mm256_mul_ps(dx, inv_length);
    const __m256 ny = _mm256_mul_ps(dy, inv_length);
    const __m256 nz = _mm256_mul_ps(dz, inv_length);

    // Probability of selecting the cylindrical side.
    const __m256 side_probability = _mm256_div_ps(
        length,
        _mm256_add_ps(length, _mm256_mul_ps(two, rad)));

    const __m256 side_mask = _mm256_cmp_ps(
        ux, side_probability, _CMP_LT_OQ);

    // Construct orthonormal basis.
    const __m256 abs_nz = _mm256_andnot_ps(
        _mm256_set1_ps(-0.0f), nz);

    const __m256 use_z = _mm256_cmp_ps(
        abs_nz, _mm256_set1_ps(0.999f), _CMP_LT_OQ);

    const __m256 hx = zero;
    const __m256 hy = _mm256_andnot_ps(use_z, one);
    const __m256 hz = _mm256_and_ps(use_z, one);

    // Tangent = normalize(helper x axis).
    const __m256 tx0 = _mm256_sub_ps(
        _mm256_mul_ps(hy, nz),
        _mm256_mul_ps(hz, ny));

    const __m256 ty0 = _mm256_sub_ps(
        _mm256_mul_ps(hz, nx),
        _mm256_mul_ps(hx, nz));

    const __m256 tz0 = _mm256_sub_ps(
        _mm256_mul_ps(hx, ny),
        _mm256_mul_ps(hy, nx));

    const __m256 tangent_length = _mm256_sqrt_ps(
        _mm256_add_ps(
            _mm256_add_ps(
                _mm256_mul_ps(tx0, tx0),
                _mm256_mul_ps(ty0, ty0)),
            _mm256_mul_ps(tz0, tz0)));

    const __m256 inv_tangent_length = _mm256_div_ps(
        one, tangent_length);

    const __m256 tx = _mm256_mul_ps(tx0, inv_tangent_length);
    const __m256 ty = _mm256_mul_ps(ty0, inv_tangent_length);
    const __m256 tz = _mm256_mul_ps(tz0, inv_tangent_length);

    // Bitangent = axis x tangent.
    const __m256 vx = _mm256_sub_ps(
        _mm256_mul_ps(ny, tz), _mm256_mul_ps(nz, ty));

    const __m256 vy = _mm256_sub_ps(
        _mm256_mul_ps(nz, tx), _mm256_mul_ps(nx, tz));

    const __m256 vz = _mm256_sub_ps(
        _mm256_mul_ps(nx, ty), _mm256_mul_ps(ny, tx));

    // Random azimuth.
    const __m256 phi = _mm256_mul_ps(uz, pi2);
    const __m256 cp = rt_mm256_cosf_approx(phi);
    const __m256 sp = rt_mm256_sinf_approx(phi);

    const __m256 rx = _mm256_add_ps(
        _mm256_mul_ps(cp, tx), _mm256_mul_ps(sp, vx));

    const __m256 ry = _mm256_add_ps(
        _mm256_mul_ps(cp, ty), _mm256_mul_ps(sp, vy));

    const __m256 rz = _mm256_add_ps(
        _mm256_mul_ps(cp, tz), _mm256_mul_ps(sp, vz));

    // Cylindrical side.
    const __m256 t = _mm256_mul_ps(uy, length);

    const __m256 side_x = _mm256_add_ps(
        _mm256_add_ps(ax, _mm256_mul_ps(nx, t)),
        _mm256_mul_ps(rx, rad));

    const __m256 side_y = _mm256_add_ps(
        _mm256_add_ps(ay, _mm256_mul_ps(ny, t)),
        _mm256_mul_ps(ry, rad));

    const __m256 side_z = _mm256_add_ps(
        _mm256_add_ps(az, _mm256_mul_ps(nz, t)),
        _mm256_mul_ps(rz, rad));

    // Select top or bottom cap.
    const __m256 cap_u = _mm256_div_ps(
        _mm256_sub_ps(ux, side_probability),
        _mm256_sub_ps(one, side_probability));

    const __m256 top_mask = _mm256_cmp_ps(
        cap_u, half, _CMP_GE_OQ);

    const __m256 sign = _mm256_blendv_ps(
        _mm256_set1_ps(-1.0f), one, top_mask);

    const __m256 cx = _mm256_blendv_ps(ax, bx, top_mask);
    const __m256 cy = _mm256_blendv_ps(ay, by, top_mask);
    const __m256 cz = _mm256_blendv_ps(az, bz, top_mask);

    // Uniform hemisphere direction.
    const __m256 cap_r = _mm256_sqrt_ps(
        _mm256_max_ps(
            zero,
            _mm256_sub_ps(one, _mm256_mul_ps(uy, uy))));

    const __m256 cap_x = _mm256_add_ps(
        _mm256_mul_ps(rx, cap_r),
        _mm256_mul_ps(nx, _mm256_mul_ps(uy, sign)));

    const __m256 cap_y = _mm256_add_ps(
        _mm256_mul_ps(ry, cap_r),
        _mm256_mul_ps(ny, _mm256_mul_ps(uy, sign)));

    const __m256 cap_z = _mm256_add_ps(
        _mm256_mul_ps(rz, cap_r),
        _mm256_mul_ps(nz, _mm256_mul_ps(uy, sign)));

    const __m256 cap_result_x = _mm256_add_ps(
        cx, _mm256_mul_ps(cap_x, rad));

    const __m256 cap_result_y = _mm256_add_ps(
        cy, _mm256_mul_ps(cap_y, rad));

    const __m256 cap_result_z = _mm256_add_ps(
        cz, _mm256_mul_ps(cap_z, rad));

    // Select side or cap result.
    _mm256_storeu_ps(r->x,
        _mm256_blendv_ps(cap_result_x, side_x, side_mask));

    _mm256_storeu_ps(r->y,
        _mm256_blendv_ps(cap_result_y, side_y, side_mask));

    _mm256_storeu_ps(r->z,
        _mm256_blendv_ps(cap_result_z, side_z, side_mask));
}