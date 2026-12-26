#include <geometry3d/intersect/cone.h>
#include <vec3d/vec3d.h>

#include <immintrin.h>
#include <math.h>
#include <string.h>

#include <rt2constants.h>

static void cone_basis(vec3d axis, vec3d *tangent, vec3d *bitangent)
{
    const vec3d helper = (fabsf(axis.z) < 0.999f)
        ? (vec3d){0.0f, 0.0f, 1.0f}
        : (vec3d){0.0f, 1.0f, 0.0f};

    vec3d t = vec3d_cross(helper, axis);
    t = vec3d_normalize(t);
    *tangent = t;
    *bitangent = vec3d_cross(axis, t);
}

int cone3d_intersect_ray(cone3d cone, ray3d ray, float *t_out)
{
    vec3d tangent;
    vec3d bitangent;
    cone_basis(cone.axis, &tangent, &bitangent);

    const vec3d oc = vec3d_sub(ray.origin, cone.center);
    const float dx = vec3d_dot(ray.direction, tangent);
    const float dy = vec3d_dot(ray.direction, bitangent);
    const float dz = vec3d_dot(ray.direction, cone.axis);
    const float ox = vec3d_dot(oc, tangent);
    const float oy = vec3d_dot(oc, bitangent);
    const float oz = vec3d_dot(oc, cone.axis);

    const float k = cone.radius / cone.height;
    const float k2 = k * k;
    float best = 0.0f;
    int found = 0;

    const float a = dx * dx + dy * dy - k2 * dz * dz;
    const float b = dx * ox + dy * oy - k2 * dz * (oz - cone.height);
    const float c = ox * ox + oy * oy - k2 * (oz - cone.height) * (oz - cone.height);
    const float disc = b * b - a * c;

    if (disc >= 0.0f && fabsf(a) > EPSILON) {
        const float s = sqrtf(fmaxf(disc, 0.0f));
        const float t0 = (-b - s) / a;
        const float t1 = (-b + s) / a;
        const float z0 = oz + t0 * dz;
        const float z1 = oz + t1 * dz;

        if (t0 > EPSILON && z0 >= -EPSILON && z0 <= cone.height + EPSILON) {
            best = t0;
            found = 1;
        }
        if (t1 > EPSILON && z1 >= -EPSILON && z1 <= cone.height + EPSILON && (!found || t1 < best)) {
            best = t1;
            found = 1;
        }
    }

    if (fabsf(dz) > EPSILON) {
        const float t_base = (0.0f - oz) / dz;
        if (t_base > EPSILON) {
            const float px = ox + t_base * dx;
            const float py = oy + t_base * dy;
            if ((px * px + py * py) <= cone.radius * cone.radius + EPSILON && (!found || t_base < best)) {
                best = t_base;
                found = 1;
            }
        }
    }

    *t_out = found ? best : 0.0f;
    return found;
}

void cone3dx8_intersect_ray(
    const cone3dx8 *restrict cone,
    const ray3dx8 *restrict ray,
    int *restrict hit,
    float *restrict t
)
{
    const __m256 zero = _mm256_setzero_ps();
    const __m256 one = _mm256_set1_ps(1.0f);
    const __m256 eps = _mm256_set1_ps(EPSILON);
    const __m256 sign = _mm256_set1_ps(-0.0f);
    const __m256 threshold = _mm256_set1_ps(0.999f);

    const __m256 ax = _mm256_loadu_ps(cone->axis.x);
    const __m256 ay = _mm256_loadu_ps(cone->axis.y);
    const __m256 az = _mm256_loadu_ps(cone->axis.z);

    const __m256 abs_az = _mm256_andnot_ps(sign, az);
    const __m256 use_z = _mm256_cmp_ps(abs_az, threshold, _CMP_LT_OQ);

    const __m256 hx = zero;
    const __m256 hy = _mm256_blendv_ps(one, zero, use_z);
    const __m256 hz = _mm256_blendv_ps(zero, one, use_z);

    __m256 tx = _mm256_sub_ps(_mm256_mul_ps(hy, az), _mm256_mul_ps(hz, ay));
    __m256 ty = _mm256_sub_ps(_mm256_mul_ps(hz, ax), _mm256_mul_ps(hx, az));
    __m256 tz = _mm256_sub_ps(_mm256_mul_ps(hx, ay), _mm256_mul_ps(hy, ax));

    const __m256 t_len = _mm256_sqrt_ps(_mm256_add_ps(_mm256_add_ps(_mm256_mul_ps(tx, tx), _mm256_mul_ps(ty, ty)), _mm256_mul_ps(tz, tz)));
    const __m256 t_inv = _mm256_div_ps(one, _mm256_max_ps(t_len, _mm256_set1_ps(1e-20f)));
    tx = _mm256_mul_ps(tx, t_inv);
    ty = _mm256_mul_ps(ty, t_inv);
    tz = _mm256_mul_ps(tz, t_inv);

    const __m256 bx = _mm256_sub_ps(_mm256_mul_ps(ay, tz), _mm256_mul_ps(az, ty));
    const __m256 by = _mm256_sub_ps(_mm256_mul_ps(az, tx), _mm256_mul_ps(ax, tz));
    const __m256 bz = _mm256_sub_ps(_mm256_mul_ps(ax, ty), _mm256_mul_ps(ay, tx));

    const __m256 ocx = _mm256_sub_ps(_mm256_loadu_ps(ray->origin.x), _mm256_loadu_ps(cone->center.x));
    const __m256 ocy = _mm256_sub_ps(_mm256_loadu_ps(ray->origin.y), _mm256_loadu_ps(cone->center.y));
    const __m256 ocz = _mm256_sub_ps(_mm256_loadu_ps(ray->origin.z), _mm256_loadu_ps(cone->center.z));

    const __m256 rdx = _mm256_loadu_ps(ray->direction.x);
    const __m256 rdy = _mm256_loadu_ps(ray->direction.y);
    const __m256 rdz = _mm256_loadu_ps(ray->direction.z);

    const __m256 dx = _mm256_add_ps(_mm256_add_ps(_mm256_mul_ps(rdx, tx), _mm256_mul_ps(rdy, ty)), _mm256_mul_ps(rdz, tz));
    const __m256 dy = _mm256_add_ps(_mm256_add_ps(_mm256_mul_ps(rdx, bx), _mm256_mul_ps(rdy, by)), _mm256_mul_ps(rdz, bz));
    const __m256 dz = _mm256_add_ps(_mm256_add_ps(_mm256_mul_ps(rdx, ax), _mm256_mul_ps(rdy, ay)), _mm256_mul_ps(rdz, az));

    const __m256 ox = _mm256_add_ps(_mm256_add_ps(_mm256_mul_ps(ocx, tx), _mm256_mul_ps(ocy, ty)), _mm256_mul_ps(ocz, tz));
    const __m256 oy = _mm256_add_ps(_mm256_add_ps(_mm256_mul_ps(ocx, bx), _mm256_mul_ps(ocy, by)), _mm256_mul_ps(ocz, bz));
    const __m256 oz = _mm256_add_ps(_mm256_add_ps(_mm256_mul_ps(ocx, ax), _mm256_mul_ps(ocy, ay)), _mm256_mul_ps(ocz, az));

    const __m256 radius = _mm256_loadu_ps(cone->radius);
    const __m256 height = _mm256_loadu_ps(cone->height);
    const __m256 k = _mm256_div_ps(radius, height);
    const __m256 k2 = _mm256_mul_ps(k, k);

    __m256 best_t = zero;
    __m256 found = zero;

    const __m256 a = _mm256_sub_ps(_mm256_add_ps(_mm256_mul_ps(dx, dx), _mm256_mul_ps(dy, dy)), _mm256_mul_ps(k2, _mm256_mul_ps(dz, dz)));
    const __m256 b = _mm256_sub_ps(_mm256_add_ps(_mm256_mul_ps(dx, ox), _mm256_mul_ps(dy, oy)), _mm256_mul_ps(k2, _mm256_mul_ps(dz, _mm256_sub_ps(oz, height))));
    const __m256 c = _mm256_sub_ps(
        _mm256_add_ps(_mm256_mul_ps(ox, ox), _mm256_mul_ps(oy, oy)),
        _mm256_mul_ps(k2, _mm256_mul_ps(_mm256_sub_ps(oz, height), _mm256_sub_ps(oz, height)))
    );
    const __m256 disc = _mm256_sub_ps(_mm256_mul_ps(b, b), _mm256_mul_ps(a, c));

    const __m256 disc_ok = _mm256_and_ps(
        _mm256_cmp_ps(disc, zero, _CMP_GE_OQ),
        _mm256_cmp_ps(_mm256_andnot_ps(sign, a), eps, _CMP_GT_OQ)
    );
    const __m256 safe_a = _mm256_blendv_ps(one, a, disc_ok);
    const __m256 s = _mm256_sqrt_ps(_mm256_max_ps(disc, zero));
    const __m256 t0 = _mm256_div_ps(_mm256_sub_ps(_mm256_sub_ps(zero, b), s), safe_a);
    const __m256 t1 = _mm256_div_ps(_mm256_add_ps(_mm256_sub_ps(zero, b), s), safe_a);

    const __m256 z0 = _mm256_add_ps(oz, _mm256_mul_ps(t0, dz));
    const __m256 z1 = _mm256_add_ps(oz, _mm256_mul_ps(t1, dz));

    const __m256 z0_ok = _mm256_and_ps(_mm256_cmp_ps(z0, _mm256_sub_ps(zero, eps), _CMP_GE_OQ), _mm256_cmp_ps(z0, _mm256_add_ps(height, eps), _CMP_LE_OQ));
    const __m256 z1_ok = _mm256_and_ps(_mm256_cmp_ps(z1, _mm256_sub_ps(zero, eps), _CMP_GE_OQ), _mm256_cmp_ps(z1, _mm256_add_ps(height, eps), _CMP_LE_OQ));

    const __m256 t0_ok = _mm256_and_ps(disc_ok, _mm256_and_ps(_mm256_cmp_ps(t0, eps, _CMP_GT_OQ), z0_ok));
    best_t = _mm256_blendv_ps(best_t, t0, t0_ok);
    found = _mm256_or_ps(found, t0_ok);

    const __m256 t1_ok = _mm256_and_ps(disc_ok, _mm256_and_ps(_mm256_cmp_ps(t1, eps, _CMP_GT_OQ), z1_ok));
    const __m256 take_t1 = _mm256_and_ps(t1_ok, _mm256_or_ps(_mm256_cmp_ps(found, zero, _CMP_EQ_OQ), _mm256_cmp_ps(t1, best_t, _CMP_LT_OQ)));
    best_t = _mm256_blendv_ps(best_t, t1, take_t1);
    found = _mm256_or_ps(found, t1_ok);

    const __m256 dz_ok = _mm256_cmp_ps(_mm256_andnot_ps(sign, dz), eps, _CMP_GT_OQ);
    const __m256 safe_dz = _mm256_blendv_ps(one, dz, dz_ok);
    const __m256 t_base = _mm256_div_ps(_mm256_sub_ps(zero, oz), safe_dz);
    const __m256 px = _mm256_add_ps(ox, _mm256_mul_ps(t_base, dx));
    const __m256 py = _mm256_add_ps(oy, _mm256_mul_ps(t_base, dy));
    const __m256 base_ok = _mm256_and_ps(
        dz_ok,
        _mm256_and_ps(
            _mm256_cmp_ps(t_base, eps, _CMP_GT_OQ),
            _mm256_cmp_ps(_mm256_add_ps(_mm256_mul_ps(px, px), _mm256_mul_ps(py, py)), _mm256_add_ps(_mm256_mul_ps(radius, radius), eps), _CMP_LE_OQ)
        )
    );
    const __m256 take_base = _mm256_and_ps(base_ok, _mm256_or_ps(_mm256_cmp_ps(found, zero, _CMP_EQ_OQ), _mm256_cmp_ps(t_base, best_t, _CMP_LT_OQ)));
    best_t = _mm256_blendv_ps(best_t, t_base, take_base);
    found = _mm256_or_ps(found, base_ok);

    _mm256_storeu_ps(t, _mm256_and_ps(best_t, found));
    const __m256i hit_values = _mm256_and_si256(_mm256_castps_si256(found), _mm256_set1_epi32(1));
    memcpy(hit, &hit_values, sizeof(hit_values));
}
