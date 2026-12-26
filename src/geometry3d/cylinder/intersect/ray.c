#include <geometry3d/intersect/cylinder.h>
#include <vec3d/vec3d.h>

#include <immintrin.h>
#include <math.h>
#include <string.h>

#include <rt2constants.h>

static void cylinder_basis(vec3d axis, vec3d *tangent, vec3d *bitangent)
{
    const vec3d helper = (fabsf(axis.z) < 0.999f)
        ? (vec3d){0.0f, 0.0f, 1.0f}
        : (vec3d){0.0f, 1.0f, 0.0f};

    vec3d t = vec3d_cross(helper, axis);
    t = vec3d_normalize(t);
    *tangent = t;
    *bitangent = vec3d_cross(axis, t);
}

int cylinder3d_intersect_ray(cylinder3d cylinder, ray3d ray, float *t_out)
{
    vec3d t_axis = cylinder.axis;
    vec3d tangent;
    vec3d bitangent;
    cylinder_basis(t_axis, &tangent, &bitangent);

    const vec3d oc = vec3d_sub(ray.origin, cylinder.center);
    const float dx = vec3d_dot(ray.direction, tangent);
    const float dy = vec3d_dot(ray.direction, bitangent);
    const float dz = vec3d_dot(ray.direction, t_axis);
    const float ox = vec3d_dot(oc, tangent);
    const float oy = vec3d_dot(oc, bitangent);
    const float oz = vec3d_dot(oc, t_axis);

    const float half_h = cylinder.height * 0.5f;
    float best = 0.0f;
    int found = 0;

    const float a = dx * dx + dy * dy;
    const float b = dx * ox + dy * oy;
    const float c = ox * ox + oy * oy - cylinder.radius * cylinder.radius;
    const float disc = b * b - a * c;

    if (disc >= 0.0f && fabsf(a) > EPSILON) {
        const float s = sqrtf(fmaxf(disc, 0.0f));
        const float t0 = (-b - s) / a;
        const float t1 = (-b + s) / a;

        const float z0 = oz + t0 * dz;
        if (t0 > EPSILON && fabsf(z0) <= half_h + EPSILON) {
            best = t0;
            found = 1;
        }

        const float z1 = oz + t1 * dz;
        if (t1 > EPSILON && fabsf(z1) <= half_h + EPSILON && (!found || t1 < best)) {
            best = t1;
            found = 1;
        }
    }

    if (fabsf(dz) > EPSILON) {
        const float t_top = (half_h - oz) / dz;
        if (t_top > EPSILON) {
            const float px = ox + t_top * dx;
            const float py = oy + t_top * dy;
            if ((px * px + py * py) <= cylinder.radius * cylinder.radius + EPSILON && (!found || t_top < best)) {
                best = t_top;
                found = 1;
            }
        }

        const float t_bot = (-half_h - oz) / dz;
        if (t_bot > EPSILON) {
            const float px = ox + t_bot * dx;
            const float py = oy + t_bot * dy;
            if ((px * px + py * py) <= cylinder.radius * cylinder.radius + EPSILON && (!found || t_bot < best)) {
                best = t_bot;
                found = 1;
            }
        }
    }

    *t_out = found ? best : 0.0f;
    return found;
}

void cylinder3dx8_intersect_ray(
    const cylinder3dx8 *restrict cylinder,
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
    const __m256 half = _mm256_set1_ps(0.5f);

    const __m256 ax = _mm256_loadu_ps(cylinder->axis.x);
    const __m256 ay = _mm256_loadu_ps(cylinder->axis.y);
    const __m256 az = _mm256_loadu_ps(cylinder->axis.z);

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

    const __m256 ocx = _mm256_sub_ps(_mm256_loadu_ps(ray->origin.x), _mm256_loadu_ps(cylinder->center.x));
    const __m256 ocy = _mm256_sub_ps(_mm256_loadu_ps(ray->origin.y), _mm256_loadu_ps(cylinder->center.y));
    const __m256 ocz = _mm256_sub_ps(_mm256_loadu_ps(ray->origin.z), _mm256_loadu_ps(cylinder->center.z));

    const __m256 rdx = _mm256_loadu_ps(ray->direction.x);
    const __m256 rdy = _mm256_loadu_ps(ray->direction.y);
    const __m256 rdz = _mm256_loadu_ps(ray->direction.z);

    const __m256 dx = _mm256_add_ps(_mm256_add_ps(_mm256_mul_ps(rdx, tx), _mm256_mul_ps(rdy, ty)), _mm256_mul_ps(rdz, tz));
    const __m256 dy = _mm256_add_ps(_mm256_add_ps(_mm256_mul_ps(rdx, bx), _mm256_mul_ps(rdy, by)), _mm256_mul_ps(rdz, bz));
    const __m256 dz = _mm256_add_ps(_mm256_add_ps(_mm256_mul_ps(rdx, ax), _mm256_mul_ps(rdy, ay)), _mm256_mul_ps(rdz, az));

    const __m256 ox = _mm256_add_ps(_mm256_add_ps(_mm256_mul_ps(ocx, tx), _mm256_mul_ps(ocy, ty)), _mm256_mul_ps(ocz, tz));
    const __m256 oy = _mm256_add_ps(_mm256_add_ps(_mm256_mul_ps(ocx, bx), _mm256_mul_ps(ocy, by)), _mm256_mul_ps(ocz, bz));
    const __m256 oz = _mm256_add_ps(_mm256_add_ps(_mm256_mul_ps(ocx, ax), _mm256_mul_ps(ocy, ay)), _mm256_mul_ps(ocz, az));

    const __m256 radius = _mm256_loadu_ps(cylinder->radius);
    const __m256 height = _mm256_loadu_ps(cylinder->height);
    const __m256 half_h = _mm256_mul_ps(height, half);
    const __m256 radius_sq = _mm256_mul_ps(radius, radius);

    __m256 best_t = zero;
    __m256 found = zero;

    const __m256 a = _mm256_add_ps(_mm256_mul_ps(dx, dx), _mm256_mul_ps(dy, dy));
    const __m256 b = _mm256_add_ps(_mm256_mul_ps(dx, ox), _mm256_mul_ps(dy, oy));
    const __m256 c = _mm256_sub_ps(_mm256_add_ps(_mm256_mul_ps(ox, ox), _mm256_mul_ps(oy, oy)), radius_sq);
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

    const __m256 t0_ok = _mm256_and_ps(
        disc_ok,
        _mm256_and_ps(
            _mm256_cmp_ps(t0, eps, _CMP_GT_OQ),
            _mm256_cmp_ps(_mm256_andnot_ps(sign, z0), _mm256_add_ps(half_h, eps), _CMP_LE_OQ)
        )
    );
    best_t = _mm256_blendv_ps(best_t, t0, t0_ok);
    found = _mm256_or_ps(found, t0_ok);

    const __m256 t1_ok = _mm256_and_ps(
        disc_ok,
        _mm256_and_ps(
            _mm256_cmp_ps(t1, eps, _CMP_GT_OQ),
            _mm256_cmp_ps(_mm256_andnot_ps(sign, z1), _mm256_add_ps(half_h, eps), _CMP_LE_OQ)
        )
    );
    const __m256 take_t1 = _mm256_and_ps(t1_ok, _mm256_or_ps(_mm256_cmp_ps(found, zero, _CMP_EQ_OQ), _mm256_cmp_ps(t1, best_t, _CMP_LT_OQ)));
    best_t = _mm256_blendv_ps(best_t, t1, take_t1);
    found = _mm256_or_ps(found, t1_ok);

    const __m256 dz_ok = _mm256_cmp_ps(_mm256_andnot_ps(sign, dz), eps, _CMP_GT_OQ);
    const __m256 safe_dz = _mm256_blendv_ps(one, dz, dz_ok);

    const __m256 t_top = _mm256_div_ps(_mm256_sub_ps(half_h, oz), safe_dz);
    const __m256 px_top = _mm256_add_ps(ox, _mm256_mul_ps(t_top, dx));
    const __m256 py_top = _mm256_add_ps(oy, _mm256_mul_ps(t_top, dy));
    const __m256 top_ok = _mm256_and_ps(
        dz_ok,
        _mm256_and_ps(
            _mm256_cmp_ps(t_top, eps, _CMP_GT_OQ),
            _mm256_cmp_ps(
                _mm256_add_ps(_mm256_mul_ps(px_top, px_top), _mm256_mul_ps(py_top, py_top)),
                _mm256_add_ps(radius_sq, eps),
                _CMP_LE_OQ
            )
        )
    );
    const __m256 take_top = _mm256_and_ps(top_ok, _mm256_or_ps(_mm256_cmp_ps(found, zero, _CMP_EQ_OQ), _mm256_cmp_ps(t_top, best_t, _CMP_LT_OQ)));
    best_t = _mm256_blendv_ps(best_t, t_top, take_top);
    found = _mm256_or_ps(found, top_ok);

    const __m256 t_bot = _mm256_div_ps(_mm256_sub_ps(_mm256_sub_ps(zero, half_h), oz), safe_dz);
    const __m256 px_bot = _mm256_add_ps(ox, _mm256_mul_ps(t_bot, dx));
    const __m256 py_bot = _mm256_add_ps(oy, _mm256_mul_ps(t_bot, dy));
    const __m256 bot_ok = _mm256_and_ps(
        dz_ok,
        _mm256_and_ps(
            _mm256_cmp_ps(t_bot, eps, _CMP_GT_OQ),
            _mm256_cmp_ps(
                _mm256_add_ps(_mm256_mul_ps(px_bot, px_bot), _mm256_mul_ps(py_bot, py_bot)),
                _mm256_add_ps(radius_sq, eps),
                _CMP_LE_OQ
            )
        )
    );
    const __m256 take_bot = _mm256_and_ps(bot_ok, _mm256_or_ps(_mm256_cmp_ps(found, zero, _CMP_EQ_OQ), _mm256_cmp_ps(t_bot, best_t, _CMP_LT_OQ)));
    best_t = _mm256_blendv_ps(best_t, t_bot, take_bot);
    found = _mm256_or_ps(found, bot_ok);

    const __m256 result_t = _mm256_and_ps(best_t, found);
    _mm256_storeu_ps(t, result_t);

    const __m256i hit_values = _mm256_and_si256(_mm256_castps_si256(found), _mm256_set1_epi32(1));
    memcpy(hit, &hit_values, sizeof(hit_values));
}
