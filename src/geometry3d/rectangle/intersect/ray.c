#include <geometry3d/intersect/rectangle.h>
#include <vec3d/vec3d.h>
#include <ray3d/arithmetic.h>

#include <immintrin.h>
#include <math.h>
#include <string.h>

#include <rt2constants.h>

int rectangle3d_intersect_ray(rectangle3d rectangle, ray3d ray, float *t)
{
    const vec3d normal = vec3d_normalize(vec3d_cross(rectangle.u_axis, rectangle.v_axis));
    const float denom = vec3d_dot(ray.direction, normal);
    const float valid = (float)(fabsf(denom) > EPSILON);
    const float safe_denom = denom + (1.0f - valid);

    const vec3d offset = vec3d_sub(rectangle.center, ray.origin);
    const float candidate = vec3d_dot(offset, normal) / safe_denom;

    const vec3d point = ray3d_at(ray, candidate);
    const vec3d local = vec3d_sub(point, rectangle.center);

    const float uu = vec3d_dot(rectangle.u_axis, rectangle.u_axis);
    const float vv = vec3d_dot(rectangle.v_axis, rectangle.v_axis);
    const float safe_uu = uu + (float)(uu <= EPSILON);
    const float safe_vv = vv + (float)(vv <= EPSILON);

    const float u = vec3d_dot(local, rectangle.u_axis) / safe_uu;
    const float v = vec3d_dot(local, rectangle.v_axis) / safe_vv;

    const float inside =
        (float)(uu > EPSILON && vv > EPSILON && fabsf(u) <= 1.0f && fabsf(v) <= 1.0f);
    const float forward = (float)(candidate > EPSILON);
    const float hit_result = valid * forward * inside;

    *t = candidate * hit_result;
    return (int)hit_result;
}

void rectangle3dx8_intersect_ray(
    const rectangle3dx8 *restrict rectangle,
    const ray3dx8 *restrict ray,
    int *restrict hit,
    float *restrict t
)
{
    const __m256 one = _mm256_set1_ps(1.0f);
    const __m256 epsilon = _mm256_set1_ps(EPSILON);
    const __m256 sign_mask = _mm256_set1_ps(-0.0f);

    const __m256 ux = _mm256_loadu_ps(rectangle->u_axis.x);
    const __m256 uy = _mm256_loadu_ps(rectangle->u_axis.y);
    const __m256 uz = _mm256_loadu_ps(rectangle->u_axis.z);

    const __m256 vx = _mm256_loadu_ps(rectangle->v_axis.x);
    const __m256 vy = _mm256_loadu_ps(rectangle->v_axis.y);
    const __m256 vz = _mm256_loadu_ps(rectangle->v_axis.z);

    __m256 nx = _mm256_sub_ps(_mm256_mul_ps(uy, vz), _mm256_mul_ps(uz, vy));
    __m256 ny = _mm256_sub_ps(_mm256_mul_ps(uz, vx), _mm256_mul_ps(ux, vz));
    __m256 nz = _mm256_sub_ps(_mm256_mul_ps(ux, vy), _mm256_mul_ps(uy, vx));

    const __m256 n_len_sq = _mm256_add_ps(
        _mm256_add_ps(_mm256_mul_ps(nx, nx), _mm256_mul_ps(ny, ny)),
        _mm256_mul_ps(nz, nz)
    );
    const __m256 n_len = _mm256_sqrt_ps(_mm256_max_ps(n_len_sq, _mm256_set1_ps(1e-20f)));
    const __m256 n_inv = _mm256_div_ps(one, n_len);

    nx = _mm256_mul_ps(nx, n_inv);
    ny = _mm256_mul_ps(ny, n_inv);
    nz = _mm256_mul_ps(nz, n_inv);

    const __m256 dx = _mm256_loadu_ps(ray->direction.x);
    const __m256 dy = _mm256_loadu_ps(ray->direction.y);
    const __m256 dz = _mm256_loadu_ps(ray->direction.z);

    const __m256 denom = _mm256_add_ps(
        _mm256_add_ps(_mm256_mul_ps(dx, nx), _mm256_mul_ps(dy, ny)),
        _mm256_mul_ps(dz, nz)
    );

    const __m256 abs_denom = _mm256_andnot_ps(sign_mask, denom);
    const __m256 valid = _mm256_cmp_ps(abs_denom, epsilon, _CMP_GT_OQ);
    const __m256 safe_denom = _mm256_blendv_ps(one, denom, valid);

    const __m256 ox = _mm256_sub_ps(_mm256_loadu_ps(rectangle->center.x), _mm256_loadu_ps(ray->origin.x));
    const __m256 oy = _mm256_sub_ps(_mm256_loadu_ps(rectangle->center.y), _mm256_loadu_ps(ray->origin.y));
    const __m256 oz = _mm256_sub_ps(_mm256_loadu_ps(rectangle->center.z), _mm256_loadu_ps(ray->origin.z));

    const __m256 numerator = _mm256_add_ps(
        _mm256_add_ps(_mm256_mul_ps(ox, nx), _mm256_mul_ps(oy, ny)),
        _mm256_mul_ps(oz, nz)
    );

    const __m256 candidate = _mm256_div_ps(numerator, safe_denom);
    const __m256 forward = _mm256_cmp_ps(candidate, epsilon, _CMP_GT_OQ);

    const __m256 px = _mm256_sub_ps(
        _mm256_add_ps(_mm256_loadu_ps(ray->origin.x), _mm256_mul_ps(dx, candidate)),
        _mm256_loadu_ps(rectangle->center.x)
    );
    const __m256 py = _mm256_sub_ps(
        _mm256_add_ps(_mm256_loadu_ps(ray->origin.y), _mm256_mul_ps(dy, candidate)),
        _mm256_loadu_ps(rectangle->center.y)
    );
    const __m256 pz = _mm256_sub_ps(
        _mm256_add_ps(_mm256_loadu_ps(ray->origin.z), _mm256_mul_ps(dz, candidate)),
        _mm256_loadu_ps(rectangle->center.z)
    );

    const __m256 uu = _mm256_add_ps(
        _mm256_add_ps(_mm256_mul_ps(ux, ux), _mm256_mul_ps(uy, uy)),
        _mm256_mul_ps(uz, uz)
    );
    const __m256 vv = _mm256_add_ps(
        _mm256_add_ps(_mm256_mul_ps(vx, vx), _mm256_mul_ps(vy, vy)),
        _mm256_mul_ps(vz, vz)
    );

    const __m256 uu_ok = _mm256_cmp_ps(uu, epsilon, _CMP_GT_OQ);
    const __m256 vv_ok = _mm256_cmp_ps(vv, epsilon, _CMP_GT_OQ);

    const __m256 local_u = _mm256_div_ps(
        _mm256_add_ps(_mm256_add_ps(_mm256_mul_ps(px, ux), _mm256_mul_ps(py, uy)), _mm256_mul_ps(pz, uz)),
        _mm256_blendv_ps(one, uu, uu_ok)
    );
    const __m256 local_v = _mm256_div_ps(
        _mm256_add_ps(_mm256_add_ps(_mm256_mul_ps(px, vx), _mm256_mul_ps(py, vy)), _mm256_mul_ps(pz, vz)),
        _mm256_blendv_ps(one, vv, vv_ok)
    );

    const __m256 abs_u = _mm256_andnot_ps(sign_mask, local_u);
    const __m256 abs_v = _mm256_andnot_ps(sign_mask, local_v);

    const __m256 inside = _mm256_and_ps(
        _mm256_and_ps(uu_ok, vv_ok),
        _mm256_and_ps(
            _mm256_cmp_ps(abs_u, one, _CMP_LE_OQ),
            _mm256_cmp_ps(abs_v, one, _CMP_LE_OQ)
        )
    );

    const __m256 result = _mm256_and_ps(_mm256_and_ps(valid, forward), inside);
    const __m256 final_t = _mm256_and_ps(candidate, result);

    _mm256_storeu_ps(t, final_t);

    const __m256i hit_values = _mm256_and_si256(
        _mm256_castps_si256(result),
        _mm256_set1_epi32(1)
    );

    memcpy(hit, &hit_values, sizeof(hit_values));
}
