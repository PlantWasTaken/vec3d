
#include <geometry3d/intersect/sphere.h>
#include <vec3d/vec3d.h>

#include <math.h>
#include <immintrin.h>
#include <string.h>

#include <rt2constants.h>

int sphere3d_intersect_ray(sphere3d sphere, ray3d ray, float *t) {
    vec3d oc = vec3d_sub(ray.origin, sphere.center);

    float a = vec3d_dot(ray.direction, ray.direction);
    float b = vec3d_dot(oc, ray.direction);
    float c = vec3d_length_sq(oc) - sphere.radius * sphere.radius;

    float discriminant = b * b - a * c;
    float valid = (float)(discriminant >= 0.0f && a > EPSILON);

    float safe_a = a + (float)(a <= EPSILON);
    float sqrt_discriminant = sqrtf(fmaxf(discriminant, 0.0f));

    float t0 = (-b - sqrt_discriminant) / safe_a;
    float t1 = (-b + sqrt_discriminant) / safe_a;

    float use_t0 = (float)(t0 >= 0.0f);
    float candidate = t0 * use_t0 + t1 * (1.0f - use_t0);

    float hit_result = valid * (float)(candidate >= 0.0f);

    *t = candidate * hit_result;

    return (int)hit_result;
}

void sphere3dx8_intersect_ray(
    const sphere3dx8 *restrict sphere,
    const ray3dx8 *restrict ray,
    int *restrict hit,
    float *restrict t
) {
    __m256 ox = _mm256_sub_ps(
        _mm256_loadu_ps(ray->origin.x),
        _mm256_loadu_ps(sphere->center.x)
    );
    __m256 oy = _mm256_sub_ps(
        _mm256_loadu_ps(ray->origin.y),
        _mm256_loadu_ps(sphere->center.y)
    );
    __m256 oz = _mm256_sub_ps(
        _mm256_loadu_ps(ray->origin.z),
        _mm256_loadu_ps(sphere->center.z)
    );

    __m256 dx = _mm256_loadu_ps(ray->direction.x);
    __m256 dy = _mm256_loadu_ps(ray->direction.y);
    __m256 dz = _mm256_loadu_ps(ray->direction.z);
    __m256 radius = _mm256_loadu_ps(sphere->radius);

    __m256 a = _mm256_add_ps(
        _mm256_add_ps(_mm256_mul_ps(dx, dx), _mm256_mul_ps(dy, dy)),
        _mm256_mul_ps(dz, dz)
    );

    __m256 b = _mm256_add_ps(
        _mm256_add_ps(_mm256_mul_ps(ox, dx), _mm256_mul_ps(oy, dy)),
        _mm256_mul_ps(oz, dz)
    );

    __m256 c = _mm256_sub_ps(
        _mm256_add_ps(
            _mm256_add_ps(_mm256_mul_ps(ox, ox), _mm256_mul_ps(oy, oy)),
            _mm256_mul_ps(oz, oz)
        ),
        _mm256_mul_ps(radius, radius)
    );

    __m256 discriminant = _mm256_sub_ps(
        _mm256_mul_ps(b, b),
        _mm256_mul_ps(a, c)
    );

    __m256 valid = _mm256_and_ps(
        _mm256_cmp_ps(discriminant, _mm256_setzero_ps(), _CMP_GE_OQ),
        _mm256_cmp_ps(a, _mm256_set1_ps(EPSILON), _CMP_GT_OQ)
    );

    __m256 safe_a = _mm256_blendv_ps(
        _mm256_set1_ps(1.0f),
        a,
        _mm256_cmp_ps(a, _mm256_set1_ps(EPSILON), _CMP_GT_OQ)
    );

    __m256 sqrt_discriminant = _mm256_sqrt_ps(
        _mm256_max_ps(discriminant, _mm256_setzero_ps())
    );

    __m256 negative_b = _mm256_sub_ps(_mm256_setzero_ps(), b);

    __m256 t0 = _mm256_div_ps(
        _mm256_sub_ps(negative_b, sqrt_discriminant),
        safe_a
    );
    __m256 t1 = _mm256_div_ps(
        _mm256_add_ps(negative_b, sqrt_discriminant),
        safe_a
    );

    __m256 use_t0 = _mm256_cmp_ps(
        t0, _mm256_setzero_ps(), _CMP_GE_OQ
    );

    __m256 candidate = _mm256_blendv_ps(t1, t0, use_t0);

    __m256 forward = _mm256_cmp_ps(
        candidate, _mm256_setzero_ps(), _CMP_GE_OQ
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
