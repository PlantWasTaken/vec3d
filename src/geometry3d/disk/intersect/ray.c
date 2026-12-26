#include <geometry3d/intersect/disk.h>
#include <vec3d/vec3d.h>
#include <ray3d/arithmetic.h>

#include <immintrin.h>
#include <math.h>
#include <string.h>

#include <rt2constants.h>

int disk3d_intersect_ray(disk3d disk, ray3d ray, float *t)
{
    const float denom = vec3d_dot(ray.direction, disk.normal);
    const float valid = (float)(fabsf(denom) > EPSILON);
    const float safe_denom = denom + (1.0f - valid);

    const vec3d offset = vec3d_sub(disk.center, ray.origin);
    const float candidate = vec3d_dot(offset, disk.normal) / safe_denom;

    const vec3d point = ray3d_at(ray, candidate);
    const vec3d delta = vec3d_sub(point, disk.center);
    const float radius_sq = disk.radius * disk.radius;
    const float inside = (float)(vec3d_dot(delta, delta) <= radius_sq + EPSILON);
    const float forward = (float)(candidate > EPSILON);
    const float hit_result = valid * forward * inside;

    *t = candidate * hit_result;
    return (int)hit_result;
}

void disk3dx8_intersect_ray(
    const disk3dx8 *restrict disk,
    const ray3dx8 *restrict ray,
    int *restrict hit,
    float *restrict t
)
{
    const __m256 one = _mm256_set1_ps(1.0f);
    const __m256 epsilon = _mm256_set1_ps(EPSILON);
    const __m256 sign_mask = _mm256_set1_ps(-0.0f);

    const __m256 dx = _mm256_loadu_ps(ray->direction.x);
    const __m256 dy = _mm256_loadu_ps(ray->direction.y);
    const __m256 dz = _mm256_loadu_ps(ray->direction.z);

    const __m256 nx = _mm256_loadu_ps(disk->normal.x);
    const __m256 ny = _mm256_loadu_ps(disk->normal.y);
    const __m256 nz = _mm256_loadu_ps(disk->normal.z);

    const __m256 denom = _mm256_add_ps(
        _mm256_add_ps(_mm256_mul_ps(dx, nx), _mm256_mul_ps(dy, ny)),
        _mm256_mul_ps(dz, nz)
    );

    const __m256 abs_denom = _mm256_andnot_ps(sign_mask, denom);
    const __m256 valid = _mm256_cmp_ps(abs_denom, epsilon, _CMP_GT_OQ);
    const __m256 safe_denom = _mm256_blendv_ps(one, denom, valid);

    const __m256 ox = _mm256_sub_ps(_mm256_loadu_ps(disk->center.x), _mm256_loadu_ps(ray->origin.x));
    const __m256 oy = _mm256_sub_ps(_mm256_loadu_ps(disk->center.y), _mm256_loadu_ps(ray->origin.y));
    const __m256 oz = _mm256_sub_ps(_mm256_loadu_ps(disk->center.z), _mm256_loadu_ps(ray->origin.z));

    const __m256 numerator = _mm256_add_ps(
        _mm256_add_ps(_mm256_mul_ps(ox, nx), _mm256_mul_ps(oy, ny)),
        _mm256_mul_ps(oz, nz)
    );

    const __m256 candidate = _mm256_div_ps(numerator, safe_denom);
    const __m256 forward = _mm256_cmp_ps(candidate, epsilon, _CMP_GT_OQ);

    const __m256 px = _mm256_add_ps(_mm256_loadu_ps(ray->origin.x), _mm256_mul_ps(dx, candidate));
    const __m256 py = _mm256_add_ps(_mm256_loadu_ps(ray->origin.y), _mm256_mul_ps(dy, candidate));
    const __m256 pz = _mm256_add_ps(_mm256_loadu_ps(ray->origin.z), _mm256_mul_ps(dz, candidate));

    const __m256 vx = _mm256_sub_ps(px, _mm256_loadu_ps(disk->center.x));
    const __m256 vy = _mm256_sub_ps(py, _mm256_loadu_ps(disk->center.y));
    const __m256 vz = _mm256_sub_ps(pz, _mm256_loadu_ps(disk->center.z));

    const __m256 dist_sq = _mm256_add_ps(
        _mm256_add_ps(_mm256_mul_ps(vx, vx), _mm256_mul_ps(vy, vy)),
        _mm256_mul_ps(vz, vz)
    );

    const __m256 radius = _mm256_loadu_ps(disk->radius);
    const __m256 radius_sq = _mm256_add_ps(_mm256_mul_ps(radius, radius), epsilon);
    const __m256 inside = _mm256_cmp_ps(dist_sq, radius_sq, _CMP_LE_OQ);

    const __m256 result = _mm256_and_ps(_mm256_and_ps(valid, forward), inside);
    const __m256 final_t = _mm256_and_ps(candidate, result);

    _mm256_storeu_ps(t, final_t);

    const __m256i hit_values = _mm256_and_si256(
        _mm256_castps_si256(result),
        _mm256_set1_epi32(1)
    );

    memcpy(hit, &hit_values, sizeof(hit_values));
}
