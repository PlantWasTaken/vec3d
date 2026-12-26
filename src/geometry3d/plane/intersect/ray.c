
#include <geometry3d/intersect/plane.h>
#include <vec3d/vec3d.h>

#include <math.h>
#include <immintrin.h>
#include <string.h>

#include <rt2constants.h>

int plane3d_intersect_ray(plane3d plane, ray3d ray, float *t) {
    vec3d offset = vec3d_sub(plane.point, ray.origin);

    float numerator = vec3d_dot(offset, plane.normal);
    float denominator = vec3d_dot(ray.direction, plane.normal);

    float valid = (float)(fabsf(denominator) > EPSILON);
    float safe_denominator = denominator + (1.0f - valid);

    float candidate = numerator / safe_denominator;
    float forward = (float)(candidate > EPSILON);
    float result = valid * forward;

    *t = candidate * result;

    return (int)result;
}

void plane3dx8_intersect_ray(
    const plane3dx8 *restrict plane,
    const ray3dx8 *restrict ray,
    int *restrict hit,
    float *restrict t
) {
    __m256 px = _mm256_loadu_ps(plane->point.x);
    __m256 py = _mm256_loadu_ps(plane->point.y);
    __m256 pz = _mm256_loadu_ps(plane->point.z);

    __m256 ox = _mm256_loadu_ps(ray->origin.x);
    __m256 oy = _mm256_loadu_ps(ray->origin.y);
    __m256 oz = _mm256_loadu_ps(ray->origin.z);

    __m256 dx = _mm256_loadu_ps(ray->direction.x);
    __m256 dy = _mm256_loadu_ps(ray->direction.y);
    __m256 dz = _mm256_loadu_ps(ray->direction.z);

    __m256 nx = _mm256_loadu_ps(plane->normal.x);
    __m256 ny = _mm256_loadu_ps(plane->normal.y);
    __m256 nz = _mm256_loadu_ps(plane->normal.z);

    __m256 offset_x = _mm256_sub_ps(px, ox);
    __m256 offset_y = _mm256_sub_ps(py, oy);
    __m256 offset_z = _mm256_sub_ps(pz, oz);

    __m256 numerator = _mm256_add_ps(
        _mm256_add_ps(
            _mm256_mul_ps(offset_x, nx),
            _mm256_mul_ps(offset_y, ny)
        ),
        _mm256_mul_ps(offset_z, nz)
    );

    __m256 denominator = _mm256_add_ps(
        _mm256_add_ps(
            _mm256_mul_ps(dx, nx),
            _mm256_mul_ps(dy, ny)
        ),
        _mm256_mul_ps(dz, nz)
    );

    __m256 abs_denominator = _mm256_andnot_ps(
        _mm256_set1_ps(-0.0f),
        denominator
    );

    __m256 valid = _mm256_cmp_ps(
        abs_denominator,
        _mm256_set1_ps(EPSILON),
        _CMP_GT_OQ
    );

    __m256 safe_denominator = _mm256_blendv_ps(
        _mm256_set1_ps(1.0f),
        denominator,
        valid
    );

    __m256 candidate = _mm256_div_ps(numerator, safe_denominator);

    __m256 forward = _mm256_cmp_ps(
        candidate,
        _mm256_set1_ps(EPSILON),
        _CMP_GT_OQ
    );

    __m256 result = _mm256_and_ps(valid, forward);

    __m256 final_t = _mm256_and_ps(candidate, result);

    _mm256_storeu_ps(t, final_t);

    __m256i hit_values = _mm256_and_si256(
        _mm256_castps_si256(result),
        _mm256_set1_epi32(1)
    );

    memcpy(hit, &hit_values, sizeof(hit_values));
}
