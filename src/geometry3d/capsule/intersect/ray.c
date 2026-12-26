#include <geometry3d/intersect/capsule.h>
#include <vec3d/vec3d.h>

#include <immintrin.h>
#include <math.h>
#include <string.h>

#include <rt2constants.h>

static int capsule_hit_sphere(vec3d center, float radius, ray3d ray, float *best, int *found)
{
    const vec3d oc = vec3d_sub(ray.origin, center);
    const float a = vec3d_dot(ray.direction, ray.direction);
    const float b = vec3d_dot(oc, ray.direction);
    const float c = vec3d_dot(oc, oc) - radius * radius;
    const float disc = b * b - a * c;
    if (disc < 0.0f || fabsf(a) <= EPSILON) return *found;
    const float s = sqrtf(fmaxf(disc, 0.0f));
    const float t0 = (-b - s) / a;
    const float t1 = (-b + s) / a;
    if (t0 > EPSILON && (!*found || t0 < *best)) { *best = t0; *found = 1; }
    if (t1 > EPSILON && (!*found || t1 < *best)) { *best = t1; *found = 1; }
    return *found;
}

int capsule3d_intersect_ray(capsule3d capsule, ray3d ray, float *t_out)
{
    const vec3d ab = vec3d_sub(capsule.b, capsule.a);
    const float ab_len_sq = vec3d_dot(ab, ab);
    float best = 0.0f;
    int found = 0;

    if (ab_len_sq <= EPSILON) {
        capsule_hit_sphere(capsule.a, capsule.radius, ray, &best, &found);
        *t_out = found ? best : 0.0f;
        return found;
    }

    const vec3d axis = vec3d_scale(ab, 1.0f / sqrtf(ab_len_sq));
    const vec3d oc = vec3d_sub(ray.origin, capsule.a);
    const float d_dot_a = vec3d_dot(ray.direction, axis);
    const float oc_dot_a = vec3d_dot(oc, axis);

    const vec3d d_perp = vec3d_sub(ray.direction, vec3d_scale(axis, d_dot_a));
    const vec3d oc_perp = vec3d_sub(oc, vec3d_scale(axis, oc_dot_a));

    const float a = vec3d_dot(d_perp, d_perp);
    const float b = vec3d_dot(d_perp, oc_perp);
    const float c = vec3d_dot(oc_perp, oc_perp) - capsule.radius * capsule.radius;
    const float disc = b * b - a * c;
    const float len = sqrtf(ab_len_sq);

    if (disc >= 0.0f && fabsf(a) > EPSILON) {
        const float s = sqrtf(fmaxf(disc, 0.0f));
        const float t0 = (-b - s) / a;
        const float t1 = (-b + s) / a;
        const float z0 = oc_dot_a + t0 * d_dot_a;
        const float z1 = oc_dot_a + t1 * d_dot_a;
        if (t0 > EPSILON && z0 >= -EPSILON && z0 <= len + EPSILON) { best = t0; found = 1; }
        if (t1 > EPSILON && z1 >= -EPSILON && z1 <= len + EPSILON && (!found || t1 < best)) { best = t1; found = 1; }
    }

    capsule_hit_sphere(capsule.a, capsule.radius, ray, &best, &found);
    capsule_hit_sphere(capsule.b, capsule.radius, ray, &best, &found);

    *t_out = found ? best : 0.0f;
    return found;
}

void capsule3dx8_intersect_ray(
    const capsule3dx8 *restrict capsule,
    const ray3dx8 *restrict ray,
    int *restrict hit,
    float *restrict t
)
{
    const __m256 zero = _mm256_setzero_ps();
    const __m256 one = _mm256_set1_ps(1.0f);
    const __m256 eps = _mm256_set1_ps(EPSILON);
    const __m256 sign = _mm256_set1_ps(-0.0f);

    const __m256 ax = _mm256_loadu_ps(capsule->a.x);
    const __m256 ay = _mm256_loadu_ps(capsule->a.y);
    const __m256 az = _mm256_loadu_ps(capsule->a.z);
    const __m256 bx = _mm256_loadu_ps(capsule->b.x);
    const __m256 by = _mm256_loadu_ps(capsule->b.y);
    const __m256 bz = _mm256_loadu_ps(capsule->b.z);
    const __m256 radius = _mm256_loadu_ps(capsule->radius);

    const __m256 abx = _mm256_sub_ps(bx, ax);
    const __m256 aby = _mm256_sub_ps(by, ay);
    const __m256 abz = _mm256_sub_ps(bz, az);
    const __m256 ab_len_sq = _mm256_add_ps(_mm256_add_ps(_mm256_mul_ps(abx, abx), _mm256_mul_ps(aby, aby)), _mm256_mul_ps(abz, abz));
    const __m256 len = _mm256_sqrt_ps(_mm256_max_ps(ab_len_sq, zero));
    const __m256 inv_len = _mm256_div_ps(one, _mm256_max_ps(len, _mm256_set1_ps(1e-20f)));
    const __m256 axisx = _mm256_mul_ps(abx, inv_len);
    const __m256 axisy = _mm256_mul_ps(aby, inv_len);
    const __m256 axisz = _mm256_mul_ps(abz, inv_len);

    const __m256 rox = _mm256_loadu_ps(ray->origin.x);
    const __m256 roy = _mm256_loadu_ps(ray->origin.y);
    const __m256 roz = _mm256_loadu_ps(ray->origin.z);
    const __m256 rdx = _mm256_loadu_ps(ray->direction.x);
    const __m256 rdy = _mm256_loadu_ps(ray->direction.y);
    const __m256 rdz = _mm256_loadu_ps(ray->direction.z);

    const __m256 ocx = _mm256_sub_ps(rox, ax);
    const __m256 ocy = _mm256_sub_ps(roy, ay);
    const __m256 ocz = _mm256_sub_ps(roz, az);

    const __m256 d_dot_a = _mm256_add_ps(_mm256_add_ps(_mm256_mul_ps(rdx, axisx), _mm256_mul_ps(rdy, axisy)), _mm256_mul_ps(rdz, axisz));
    const __m256 oc_dot_a = _mm256_add_ps(_mm256_add_ps(_mm256_mul_ps(ocx, axisx), _mm256_mul_ps(ocy, axisy)), _mm256_mul_ps(ocz, axisz));

    const __m256 dpx = _mm256_sub_ps(rdx, _mm256_mul_ps(axisx, d_dot_a));
    const __m256 dpy = _mm256_sub_ps(rdy, _mm256_mul_ps(axisy, d_dot_a));
    const __m256 dpz = _mm256_sub_ps(rdz, _mm256_mul_ps(axisz, d_dot_a));
    const __m256 ocpx = _mm256_sub_ps(ocx, _mm256_mul_ps(axisx, oc_dot_a));
    const __m256 ocpy = _mm256_sub_ps(ocy, _mm256_mul_ps(axisy, oc_dot_a));
    const __m256 ocpz = _mm256_sub_ps(ocz, _mm256_mul_ps(axisz, oc_dot_a));

    __m256 best_t = zero;
    __m256 found = zero;

    /* cylinder body */
    const __m256 a = _mm256_add_ps(_mm256_add_ps(_mm256_mul_ps(dpx, dpx), _mm256_mul_ps(dpy, dpy)), _mm256_mul_ps(dpz, dpz));
    const __m256 b = _mm256_add_ps(_mm256_add_ps(_mm256_mul_ps(dpx, ocpx), _mm256_mul_ps(dpy, ocpy)), _mm256_mul_ps(dpz, ocpz));
    const __m256 c = _mm256_sub_ps(_mm256_add_ps(_mm256_add_ps(_mm256_mul_ps(ocpx, ocpx), _mm256_mul_ps(ocpy, ocpy)), _mm256_mul_ps(ocpz, ocpz)), _mm256_mul_ps(radius, radius));
    const __m256 disc = _mm256_sub_ps(_mm256_mul_ps(b, b), _mm256_mul_ps(a, c));
    const __m256 disc_ok = _mm256_and_ps(_mm256_cmp_ps(disc, zero, _CMP_GE_OQ), _mm256_cmp_ps(_mm256_andnot_ps(sign, a), eps, _CMP_GT_OQ));
    const __m256 safe_a = _mm256_blendv_ps(one, a, disc_ok);
    const __m256 s = _mm256_sqrt_ps(_mm256_max_ps(disc, zero));
    const __m256 t0 = _mm256_div_ps(_mm256_sub_ps(_mm256_sub_ps(zero, b), s), safe_a);
    const __m256 t1 = _mm256_div_ps(_mm256_add_ps(_mm256_sub_ps(zero, b), s), safe_a);
    const __m256 z0 = _mm256_add_ps(oc_dot_a, _mm256_mul_ps(t0, d_dot_a));
    const __m256 z1 = _mm256_add_ps(oc_dot_a, _mm256_mul_ps(t1, d_dot_a));
    const __m256 z0_ok = _mm256_and_ps(_mm256_cmp_ps(z0, _mm256_sub_ps(zero, eps), _CMP_GE_OQ), _mm256_cmp_ps(z0, _mm256_add_ps(len, eps), _CMP_LE_OQ));
    const __m256 z1_ok = _mm256_and_ps(_mm256_cmp_ps(z1, _mm256_sub_ps(zero, eps), _CMP_GE_OQ), _mm256_cmp_ps(z1, _mm256_add_ps(len, eps), _CMP_LE_OQ));
    const __m256 t0_ok = _mm256_and_ps(disc_ok, _mm256_and_ps(_mm256_cmp_ps(t0, eps, _CMP_GT_OQ), z0_ok));
    best_t = _mm256_blendv_ps(best_t, t0, t0_ok);
    found = _mm256_or_ps(found, t0_ok);
    const __m256 t1_ok = _mm256_and_ps(disc_ok, _mm256_and_ps(_mm256_cmp_ps(t1, eps, _CMP_GT_OQ), z1_ok));
    const __m256 take_t1 = _mm256_and_ps(t1_ok, _mm256_or_ps(_mm256_cmp_ps(found, zero, _CMP_EQ_OQ), _mm256_cmp_ps(t1, best_t, _CMP_LT_OQ)));
    best_t = _mm256_blendv_ps(best_t, t1, take_t1);
    found = _mm256_or_ps(found, t1_ok);

    /* caps as spheres */
    for (int cap = 0; cap < 2; ++cap) {
        const __m256 cx = cap == 0 ? ax : bx;
        const __m256 cy = cap == 0 ? ay : by;
        const __m256 cz = cap == 0 ? az : bz;
        const __m256 oc2x = _mm256_sub_ps(rox, cx);
        const __m256 oc2y = _mm256_sub_ps(roy, cy);
        const __m256 oc2z = _mm256_sub_ps(roz, cz);
        const __m256 sa = _mm256_add_ps(_mm256_add_ps(_mm256_mul_ps(rdx, rdx), _mm256_mul_ps(rdy, rdy)), _mm256_mul_ps(rdz, rdz));
        const __m256 sb = _mm256_add_ps(_mm256_add_ps(_mm256_mul_ps(oc2x, rdx), _mm256_mul_ps(oc2y, rdy)), _mm256_mul_ps(oc2z, rdz));
        const __m256 sc = _mm256_sub_ps(_mm256_add_ps(_mm256_add_ps(_mm256_mul_ps(oc2x, oc2x), _mm256_mul_ps(oc2y, oc2y)), _mm256_mul_ps(oc2z, oc2z)), _mm256_mul_ps(radius, radius));
        const __m256 sdisc = _mm256_sub_ps(_mm256_mul_ps(sb, sb), _mm256_mul_ps(sa, sc));
        const __m256 sok = _mm256_and_ps(_mm256_cmp_ps(sdisc, zero, _CMP_GE_OQ), _mm256_cmp_ps(sa, eps, _CMP_GT_OQ));
        const __m256 safe_sa = _mm256_blendv_ps(one, sa, sok);
        const __m256 ss = _mm256_sqrt_ps(_mm256_max_ps(sdisc, zero));
        const __m256 st0 = _mm256_div_ps(_mm256_sub_ps(_mm256_sub_ps(zero, sb), ss), safe_sa);
        const __m256 st1 = _mm256_div_ps(_mm256_add_ps(_mm256_sub_ps(zero, sb), ss), safe_sa);
        const __m256 st0_ok = _mm256_and_ps(sok, _mm256_cmp_ps(st0, eps, _CMP_GT_OQ));
        const __m256 take_st0 = _mm256_and_ps(st0_ok, _mm256_or_ps(_mm256_cmp_ps(found, zero, _CMP_EQ_OQ), _mm256_cmp_ps(st0, best_t, _CMP_LT_OQ)));
        best_t = _mm256_blendv_ps(best_t, st0, take_st0);
        found = _mm256_or_ps(found, st0_ok);
        const __m256 st1_ok = _mm256_and_ps(sok, _mm256_cmp_ps(st1, eps, _CMP_GT_OQ));
        const __m256 take_st1 = _mm256_and_ps(st1_ok, _mm256_or_ps(_mm256_cmp_ps(found, zero, _CMP_EQ_OQ), _mm256_cmp_ps(st1, best_t, _CMP_LT_OQ)));
        best_t = _mm256_blendv_ps(best_t, st1, take_st1);
        found = _mm256_or_ps(found, st1_ok);
    }

    _mm256_storeu_ps(t, _mm256_and_ps(best_t, found));
    const __m256i hit_values = _mm256_and_si256(_mm256_castps_si256(found), _mm256_set1_epi32(1));
    memcpy(hit, &hit_values, sizeof(hit_values));
}
