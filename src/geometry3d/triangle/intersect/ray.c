#include <geometry3d/intersect/triangle.h>
#include <vec3d/vec3d.h>

#include <immintrin.h>
#include <math.h>
#include <string.h>

#include <rt2constants.h>

int triangle3d_intersect_ray(triangle3d triangle, ray3d ray, float *t)
{
    const vec3d edge1 = vec3d_sub(triangle.b, triangle.a);
    const vec3d edge2 = vec3d_sub(triangle.c, triangle.a);
    const vec3d pvec = vec3d_cross(ray.direction, edge2);
    const float det = vec3d_dot(edge1, pvec);

    if (fabsf(det) <= EPSILON) {
        *t = 0.0f;
        return 0;
    }

    const float inv_det = 1.0f / det;
    const vec3d tvec = vec3d_sub(ray.origin, triangle.a);
    const float u = vec3d_dot(tvec, pvec) * inv_det;

    if (u < 0.0f || u > 1.0f) {
        *t = 0.0f;
        return 0;
    }

    const vec3d qvec = vec3d_cross(tvec, edge1);
    const float v = vec3d_dot(ray.direction, qvec) * inv_det;

    if (v < 0.0f || (u + v) > 1.0f) {
        *t = 0.0f;
        return 0;
    }

    const float candidate = vec3d_dot(edge2, qvec) * inv_det;
    if (candidate <= EPSILON) {
        *t = 0.0f;
        return 0;
    }

    *t = candidate;
    return 1;
}

void triangle3dx8_intersect_ray(
    const triangle3dx8 *restrict triangle,
    const ray3dx8 *restrict ray,
    int *restrict hit,
    float *restrict t
)
{
    const __m256 zero = _mm256_setzero_ps();
    const __m256 one = _mm256_set1_ps(1.0f);
    const __m256 epsilon = _mm256_set1_ps(EPSILON);
    const __m256 sign_mask = _mm256_set1_ps(-0.0f);

    const __m256 ax = _mm256_loadu_ps(triangle->a.x);
    const __m256 ay = _mm256_loadu_ps(triangle->a.y);
    const __m256 az = _mm256_loadu_ps(triangle->a.z);

    const __m256 edge1x = _mm256_sub_ps(_mm256_loadu_ps(triangle->b.x), ax);
    const __m256 edge1y = _mm256_sub_ps(_mm256_loadu_ps(triangle->b.y), ay);
    const __m256 edge1z = _mm256_sub_ps(_mm256_loadu_ps(triangle->b.z), az);

    const __m256 edge2x = _mm256_sub_ps(_mm256_loadu_ps(triangle->c.x), ax);
    const __m256 edge2y = _mm256_sub_ps(_mm256_loadu_ps(triangle->c.y), ay);
    const __m256 edge2z = _mm256_sub_ps(_mm256_loadu_ps(triangle->c.z), az);

    const __m256 dx = _mm256_loadu_ps(ray->direction.x);
    const __m256 dy = _mm256_loadu_ps(ray->direction.y);
    const __m256 dz = _mm256_loadu_ps(ray->direction.z);

    const __m256 pvecx = _mm256_sub_ps(_mm256_mul_ps(dy, edge2z), _mm256_mul_ps(dz, edge2y));
    const __m256 pvecy = _mm256_sub_ps(_mm256_mul_ps(dz, edge2x), _mm256_mul_ps(dx, edge2z));
    const __m256 pvecz = _mm256_sub_ps(_mm256_mul_ps(dx, edge2y), _mm256_mul_ps(dy, edge2x));

    const __m256 det = _mm256_add_ps(
        _mm256_add_ps(_mm256_mul_ps(edge1x, pvecx), _mm256_mul_ps(edge1y, pvecy)),
        _mm256_mul_ps(edge1z, pvecz)
    );

    const __m256 det_ok = _mm256_cmp_ps(_mm256_andnot_ps(sign_mask, det), epsilon, _CMP_GT_OQ);
    const __m256 safe_det = _mm256_blendv_ps(one, det, det_ok);
    const __m256 inv_det = _mm256_div_ps(one, safe_det);

    const __m256 tvecx = _mm256_sub_ps(_mm256_loadu_ps(ray->origin.x), ax);
    const __m256 tvecy = _mm256_sub_ps(_mm256_loadu_ps(ray->origin.y), ay);
    const __m256 tvecz = _mm256_sub_ps(_mm256_loadu_ps(ray->origin.z), az);

    const __m256 u = _mm256_mul_ps(
        _mm256_add_ps(
            _mm256_add_ps(_mm256_mul_ps(tvecx, pvecx), _mm256_mul_ps(tvecy, pvecy)),
            _mm256_mul_ps(tvecz, pvecz)
        ),
        inv_det
    );

    const __m256 u_ok = _mm256_and_ps(
        _mm256_cmp_ps(u, zero, _CMP_GE_OQ),
        _mm256_cmp_ps(u, one, _CMP_LE_OQ)
    );

    const __m256 qvecx = _mm256_sub_ps(_mm256_mul_ps(tvecy, edge1z), _mm256_mul_ps(tvecz, edge1y));
    const __m256 qvecy = _mm256_sub_ps(_mm256_mul_ps(tvecz, edge1x), _mm256_mul_ps(tvecx, edge1z));
    const __m256 qvecz = _mm256_sub_ps(_mm256_mul_ps(tvecx, edge1y), _mm256_mul_ps(tvecy, edge1x));

    const __m256 v = _mm256_mul_ps(
        _mm256_add_ps(
            _mm256_add_ps(_mm256_mul_ps(dx, qvecx), _mm256_mul_ps(dy, qvecy)),
            _mm256_mul_ps(dz, qvecz)
        ),
        inv_det
    );

    const __m256 uv = _mm256_add_ps(u, v);
    const __m256 v_ok = _mm256_and_ps(
        _mm256_cmp_ps(v, zero, _CMP_GE_OQ),
        _mm256_cmp_ps(uv, one, _CMP_LE_OQ)
    );

    const __m256 candidate = _mm256_mul_ps(
        _mm256_add_ps(
            _mm256_add_ps(_mm256_mul_ps(edge2x, qvecx), _mm256_mul_ps(edge2y, qvecy)),
            _mm256_mul_ps(edge2z, qvecz)
        ),
        inv_det
    );

    const __m256 forward = _mm256_cmp_ps(candidate, epsilon, _CMP_GT_OQ);
    const __m256 result = _mm256_and_ps(_mm256_and_ps(_mm256_and_ps(det_ok, u_ok), v_ok), forward);
    const __m256 final_t = _mm256_and_ps(candidate, result);

    _mm256_storeu_ps(t, final_t);

    const __m256i hit_values = _mm256_and_si256(
        _mm256_castps_si256(result),
        _mm256_set1_epi32(1)
    );

    memcpy(hit, &hit_values, sizeof(hit_values));
}
