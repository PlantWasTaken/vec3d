#include <vec3d/generate.h>
#include <vec3d/vector.h>
#include <vec3d/constants.h>

#include <m256/m256.h>
#include <immintrin.h>


vec3d vec3d_random_in_cylinder(
    vec3d center,
    vec3d axis,
    float radius,
    float height,
    vec3d u)
{
    const float radial = radius * sqrtf(u.x);
    const float theta = PI2 * u.y;
    const float axial = height * (u.z - 0.5f);

    const float cp = cosf(theta);
    const float sp = sinf(theta);

    // Construct an orthonormal basis around the axis.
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
        tangent.z * tangent.z);

    tangent.x /= tangent_length;
    tangent.y /= tangent_length;
    tangent.z /= tangent_length;

    const vec3d bitangent = {
        axis.y * tangent.z - axis.z * tangent.y,
        axis.z * tangent.x - axis.x * tangent.z,
        axis.x * tangent.y - axis.y * tangent.x
    };

    return (vec3d){
        center.x + radial * (cp * tangent.x + sp * bitangent.x)
                + axial * axis.x,

        center.y + radial * (cp * tangent.y + sp * bitangent.y)
                + axial * axis.y,

        center.z + radial * (cp * tangent.z + sp * bitangent.z)
                + axial * axis.z
    };
}

void vec3dx8_random_in_cylinder(
    const vec3dx8 *restrict center,
    const vec3dx8 *restrict axis,
    float radius,
    float height,
    const vec3dx8 *restrict u,
    vec3dx8 *restrict r)
{
    const __m256 zero = _mm256_setzero_ps();
    const __m256 one = _mm256_set1_ps(1.0f);
    const __m256 half = _mm256_set1_ps(0.5f);

    const __m256 rad = _mm256_set1_ps(radius);
    const __m256 h = _mm256_set1_ps(height);
    const __m256 pi2 = _mm256_set1_ps(PI2);

    const __m256 cx = _mm256_loadu_ps(center->x);
    const __m256 cy = _mm256_loadu_ps(center->y);
    const __m256 cz = _mm256_loadu_ps(center->z);

    const __m256 nx = _mm256_loadu_ps(axis->x);
    const __m256 ny = _mm256_loadu_ps(axis->y);
    const __m256 nz = _mm256_loadu_ps(axis->z);

    const __m256 ux = _mm256_loadu_ps(u->x);
    const __m256 uy = _mm256_loadu_ps(u->y);
    const __m256 uz = _mm256_loadu_ps(u->z);

    // Local cylinder coordinates.
    const __m256 radial = _mm256_mul_ps(
        rad, _mm256_sqrt_ps(ux));

    const __m256 theta = _mm256_mul_ps(uy, pi2);

    const __m256 axial = _mm256_mul_ps(
        h, _mm256_sub_ps(uz, half));

    const __m256 cp = rt_mm256_cosf_approx(theta);
    const __m256 sp = rt_mm256_sinf_approx(theta);

    // Select helper vector.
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
        _mm256_mul_ps(ny, tz),
        _mm256_mul_ps(nz, ty));

    const __m256 vy = _mm256_sub_ps(
        _mm256_mul_ps(nz, tx),
        _mm256_mul_ps(nx, tz));

    const __m256 vz = _mm256_sub_ps(
        _mm256_mul_ps(nx, ty),
        _mm256_mul_ps(ny, tx));

    // Transform local coordinates into world space.
    const __m256 local_x = _mm256_add_ps(
        _mm256_mul_ps(cp, tx),
        _mm256_mul_ps(sp, vx));

    const __m256 local_y = _mm256_add_ps(
        _mm256_mul_ps(cp, ty),
        _mm256_mul_ps(sp, vy));

    const __m256 local_z = _mm256_add_ps(
        _mm256_mul_ps(cp, tz),
        _mm256_mul_ps(sp, vz));

    const __m256 result_x = _mm256_add_ps(
        cx,
        _mm256_add_ps(
            _mm256_mul_ps(radial, local_x),
            _mm256_mul_ps(axial, nx)));

    const __m256 result_y = _mm256_add_ps(
        cy,
        _mm256_add_ps(
            _mm256_mul_ps(radial, local_y),
            _mm256_mul_ps(axial, ny)));

    const __m256 result_z = _mm256_add_ps(
        cz,
        _mm256_add_ps(
            _mm256_mul_ps(radial, local_z),
            _mm256_mul_ps(axial, nz)));

    _mm256_storeu_ps(r->x, result_x);
    _mm256_storeu_ps(r->y, result_y);
    _mm256_storeu_ps(r->z, result_z);
}