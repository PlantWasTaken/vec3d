#include <geometry3d/intersect/aabb.h>
#include <vec3d/vec3d.h>

#include <immintrin.h>
#include <math.h>
#include <string.h>

#include <rt2constants.h>

static void aabb_slab(float origin, float dir, float min_v, float max_v, float *tmin, float *tmax, int *valid)
{
    const float abs_dir = fabsf(dir);
    if (abs_dir <= EPSILON) {
        if (origin < min_v || origin > max_v) {
            *valid = 0;
        }
        return;
    }

    const float inv = 1.0f / dir;
    float t0 = (min_v - origin) * inv;
    float t1 = (max_v - origin) * inv;
    if (t0 > t1) {
        const float tmp = t0;
        t0 = t1;
        t1 = tmp;
    }
    if (t0 > *tmin) *tmin = t0;
    if (t1 < *tmax) *tmax = t1;
}

int aabb3d_intersect_ray(aabb3d box, ray3d ray, float *t)
{
    float tmin = -1e30f;
    float tmax = 1e30f;
    int valid = 1;

    aabb_slab(ray.origin.x, ray.direction.x, box.min.x, box.max.x, &tmin, &tmax, &valid);
    aabb_slab(ray.origin.y, ray.direction.y, box.min.y, box.max.y, &tmin, &tmax, &valid);
    aabb_slab(ray.origin.z, ray.direction.z, box.min.z, box.max.z, &tmin, &tmax, &valid);

    if (!valid || tmax < tmin || tmax <= EPSILON) {
        *t = 0.0f;
        return 0;
    }

    const float candidate = (tmin > EPSILON) ? tmin : tmax;
    if (candidate <= EPSILON) {
        *t = 0.0f;
        return 0;
    }

    *t = candidate;
    return 1;
}

void aabb3dx8_intersect_ray(
    const aabb3dx8 *restrict box,
    const ray3dx8 *restrict ray,
    int *restrict hit,
    float *restrict t
)
{
    const __m256 one = _mm256_set1_ps(1.0f);
    const __m256 eps = _mm256_set1_ps(EPSILON);
    const __m256 neg_big = _mm256_set1_ps(-1e30f);
    const __m256 pos_big = _mm256_set1_ps(1e30f);
    const __m256 sign_mask = _mm256_set1_ps(-0.0f);

    __m256 tmin = neg_big;
    __m256 tmax = pos_big;
    __m256 valid = _mm256_castsi256_ps(_mm256_set1_epi32(-1));

    const __m256 origin[3] = {
        _mm256_loadu_ps(ray->origin.x),
        _mm256_loadu_ps(ray->origin.y),
        _mm256_loadu_ps(ray->origin.z)
    };
    const __m256 dir[3] = {
        _mm256_loadu_ps(ray->direction.x),
        _mm256_loadu_ps(ray->direction.y),
        _mm256_loadu_ps(ray->direction.z)
    };
    const __m256 minv[3] = {
        _mm256_loadu_ps(box->min.x),
        _mm256_loadu_ps(box->min.y),
        _mm256_loadu_ps(box->min.z)
    };
    const __m256 maxv[3] = {
        _mm256_loadu_ps(box->max.x),
        _mm256_loadu_ps(box->max.y),
        _mm256_loadu_ps(box->max.z)
    };

    for (int axis = 0; axis < 3; ++axis) {
        const __m256 abs_dir = _mm256_andnot_ps(sign_mask, dir[axis]);
        const __m256 parallel = _mm256_cmp_ps(abs_dir, eps, _CMP_LE_OQ);
        const __m256 outside = _mm256_or_ps(
            _mm256_cmp_ps(origin[axis], minv[axis], _CMP_LT_OQ),
            _mm256_cmp_ps(origin[axis], maxv[axis], _CMP_GT_OQ)
        );
        valid = _mm256_andnot_ps(_mm256_and_ps(parallel, outside), valid);

        const __m256 inv = _mm256_div_ps(one, dir[axis]);
        __m256 t0 = _mm256_mul_ps(_mm256_sub_ps(minv[axis], origin[axis]), inv);
        __m256 t1 = _mm256_mul_ps(_mm256_sub_ps(maxv[axis], origin[axis]), inv);
        const __m256 swap = _mm256_cmp_ps(t0, t1, _CMP_GT_OQ);
        const __m256 t0s = _mm256_blendv_ps(t0, t1, swap);
        const __m256 t1s = _mm256_blendv_ps(t1, t0, swap);

        const __m256 tmin_new = _mm256_max_ps(tmin, t0s);
        const __m256 tmax_new = _mm256_min_ps(tmax, t1s);
        tmin = _mm256_blendv_ps(tmin_new, tmin, parallel);
        tmax = _mm256_blendv_ps(tmax_new, tmax, parallel);
    }

    const __m256 tmax_ge_tmin = _mm256_cmp_ps(tmax, tmin, _CMP_GE_OQ);
    const __m256 tmax_ok = _mm256_cmp_ps(tmax, eps, _CMP_GT_OQ);
    __m256 result = _mm256_and_ps(valid, _mm256_and_ps(tmax_ge_tmin, tmax_ok));

    const __m256 use_tmin = _mm256_cmp_ps(tmin, eps, _CMP_GT_OQ);
    __m256 candidate = _mm256_blendv_ps(tmax, tmin, use_tmin);
    result = _mm256_and_ps(result, _mm256_cmp_ps(candidate, eps, _CMP_GT_OQ));
    candidate = _mm256_and_ps(candidate, result);

    _mm256_storeu_ps(t, candidate);
    const __m256i hit_values = _mm256_and_si256(_mm256_castps_si256(result), _mm256_set1_epi32(1));
    memcpy(hit, &hit_values, sizeof(hit_values));
}
