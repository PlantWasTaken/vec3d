
#include <geometry3d/intersect/sphere.h>
#include <vec3d/vec3d.h>

#include <math.h>
#include <immintrin.h>
#include <string.h>

#include <rt2constants.h>

int sphere3d_intersect_ray(sphere3d sphere, ray3d ray, float *t) {
    const vec3d oc = vec3d_sub(ray.origin, sphere.center);

    const float a = vec3d_dot(ray.direction, ray.direction);
    const float b = vec3d_dot(oc, ray.direction);
    const float c = vec3d_length_sq(oc) - sphere.radius * sphere.radius;

    const float discriminant = b * b - a * c;
    const float valid = (float)(discriminant >= 0.0f && a > EPSILON);

    const float safe_a = a + (float)(a <= EPSILON);
    const float sqrt_discriminant = sqrtf(fmaxf(discriminant, 0.0f));

    const float t0 = (-b - sqrt_discriminant) / safe_a;
    const float t1 = (-b + sqrt_discriminant) / safe_a;

    const float candidate = t0 > EPSILON ? t0 : t1;
    const float hit_result = valid * (float)(candidate > EPSILON);

    *t = candidate * hit_result;

    return (int)hit_result;
}

void sphere3dx8_intersect_ray(
    const sphere3dx8 *restrict sphere,
    const ray3dx8 *restrict ray,
    int *restrict hit,
    float *restrict t
) {
    const __m256 zero = _mm256_setzero_ps();
    const __m256 one = _mm256_set1_ps(1.0f);
    const __m256 epsilon = _mm256_set1_ps(EPSILON);

    const __m256 ox = _mm256_sub_ps(
        _mm256_loadu_ps(ray->origin.x),
        _mm256_loadu_ps(sphere->center.x)
    );
    const __m256 oy = _mm256_sub_ps(
        _mm256_loadu_ps(ray->origin.y),
        _mm256_loadu_ps(sphere->center.y)
    );
    const __m256 oz = _mm256_sub_ps(
        _mm256_loadu_ps(ray->origin.z),
        _mm256_loadu_ps(sphere->center.z)
    );

    const __m256 dx = _mm256_loadu_ps(ray->direction.x);
    const __m256 dy = _mm256_loadu_ps(ray->direction.y);
    const __m256 dz = _mm256_loadu_ps(ray->direction.z);
    const __m256 radius = _mm256_loadu_ps(sphere->radius);

    const __m256 a = _mm256_add_ps(
        _mm256_add_ps(
            _mm256_mul_ps(dx, dx),
            _mm256_mul_ps(dy, dy)
        ),
        _mm256_mul_ps(dz, dz)
    );

    const __m256 b = _mm256_add_ps(
        _mm256_add_ps(
            _mm256_mul_ps(ox, dx),
            _mm256_mul_ps(oy, dy)
        ),
        _mm256_mul_ps(oz, dz)
    );

    const __m256 c = _mm256_sub_ps(
        _mm256_add_ps(
            _mm256_add_ps(
                _mm256_mul_ps(ox, ox),
                _mm256_mul_ps(oy, oy)
            ),
            _mm256_mul_ps(oz, oz)
        ),
        _mm256_mul_ps(radius, radius)
    );

    const __m256 discriminant = _mm256_sub_ps(
        _mm256_mul_ps(b, b),
        _mm256_mul_ps(a, c)
    );

    const __m256 valid = _mm256_and_ps(
        _mm256_cmp_ps(discriminant, zero, _CMP_GE_OQ),
        _mm256_cmp_ps(a, epsilon, _CMP_GT_OQ)
    );

    const __m256 safe_a = _mm256_blendv_ps(
        one,
        a,
        _mm256_cmp_ps(a, epsilon, _CMP_GT_OQ)
    );

    const __m256 sqrt_discriminant = _mm256_sqrt_ps(
        _mm256_max_ps(discriminant, zero)
    );

    const __m256 negative_b = _mm256_sub_ps(zero, b);

    const __m256 t0 = _mm256_div_ps(
        _mm256_sub_ps(negative_b, sqrt_discriminant),
        safe_a
    );

    const __m256 t1 = _mm256_div_ps(
        _mm256_add_ps(negative_b, sqrt_discriminant),
        safe_a
    );

    const __m256 use_t0 = _mm256_cmp_ps(
        t0,
        epsilon,
        _CMP_GT_OQ
    );

    const __m256 candidate = _mm256_blendv_ps(
        t1,
        t0,
        use_t0
    );

    const __m256 forward = _mm256_cmp_ps(
        candidate,
        epsilon,
        _CMP_GT_OQ
    );

    const __m256 result = _mm256_and_ps(valid, forward);
    const __m256 final_t = _mm256_and_ps(candidate, result);

    _mm256_storeu_ps(t, final_t);

    const __m256i hit_values = _mm256_and_si256(
        _mm256_castps_si256(result),
        _mm256_set1_epi32(1)
    );

    memcpy(hit, &hit_values, sizeof(hit_values));
}