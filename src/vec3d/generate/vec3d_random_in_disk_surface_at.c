#include <vec3d/generate.h>
#include <math.h>
#include <rt2constants.h>

#include <vec3d/vector.h>

#include <m256/m256.h>
#include <immintrin.h>


vec3d vec3d_random_in_disk_surface_at(
    vec3d center,
    vec3d normal,
    float radius,
    vec3d u
)
{
    const vec3d local = vec3d_random_in_disk(u);

    const vec3d helper = fabsf(normal.z) < 0.999f
        ? (vec3d){0.0f, 0.0f, 1.0f}
        : (vec3d){1.0f, 0.0f, 0.0f};

    const vec3d tangent = vec3d_normalize(
        vec3d_cross(helper, normal)
    );

    const vec3d bitangent = vec3d_cross(normal, tangent);

    return (vec3d){
        .x = center.x + radius * (
            local.x * tangent.x + local.y * bitangent.x
        ),
        .y = center.y + radius * (
            local.x * tangent.y + local.y * bitangent.y
        ),
        .z = center.z + radius * (
            local.x * tangent.z + local.y * bitangent.z
        )
    };
}

void vec3dx8_random_in_disk_surface_at(
    const vec3dx8 *restrict center,
    const vec3dx8 *restrict normal,
    float radius,
    const vec3dx8 *restrict u,
    vec3dx8 *restrict r
)
{
    const __m256 zero = _mm256_setzero_ps();
    const __m256 one = _mm256_set1_ps(1.0f);
    const __m256 threshold = _mm256_set1_ps(0.999f);
    const __m256 radius_v = _mm256_set1_ps(radius);

    vec3dx8 local;
    vec3dx8_random_in_disk(u, &local);

    //const __m256 nx = _mm256_loadu_ps(normal->x);
    //const __m256 ny = _mm256_loadu_ps(normal->y);
    const __m256 nz = _mm256_loadu_ps(normal->z);

    const __m256 abs_nz = _mm256_andnot_ps(
        _mm256_set1_ps(-0.0f), nz
    );

    const __m256 use_z = _mm256_cmp_ps(
        abs_nz, threshold, _CMP_LT_OQ
    );

    vec3dx8 helper;
    _mm256_storeu_ps(helper.x, _mm256_blendv_ps(one, zero, use_z));
    _mm256_storeu_ps(helper.y, zero);
    _mm256_storeu_ps(helper.z, _mm256_blendv_ps(zero, one, use_z));

    vec3dx8 tangent;
    vec3dx8_cross(&helper, normal, &tangent);
    vec3dx8_normalize(&tangent, &tangent);

    vec3dx8 bitangent;
    vec3dx8_cross(normal, &tangent, &bitangent);

    const __m256 lx = _mm256_loadu_ps(local.x);
    const __m256 ly = _mm256_loadu_ps(local.y);

    const __m256 tx = _mm256_loadu_ps(tangent.x);
    const __m256 ty = _mm256_loadu_ps(tangent.y);
    const __m256 tz = _mm256_loadu_ps(tangent.z);

    const __m256 bx = _mm256_loadu_ps(bitangent.x);
    const __m256 by = _mm256_loadu_ps(bitangent.y);
    const __m256 bz = _mm256_loadu_ps(bitangent.z);

    const __m256 cx = _mm256_loadu_ps(center->x);
    const __m256 cy = _mm256_loadu_ps(center->y);
    const __m256 cz = _mm256_loadu_ps(center->z);

    _mm256_storeu_ps(r->x,
        _mm256_add_ps(cx, _mm256_mul_ps(radius_v,
            _mm256_add_ps(_mm256_mul_ps(lx, tx), _mm256_mul_ps(ly, bx)))));

    _mm256_storeu_ps(r->y,
        _mm256_add_ps(cy, _mm256_mul_ps(radius_v,
            _mm256_add_ps(_mm256_mul_ps(lx, ty), _mm256_mul_ps(ly, by)))));

    _mm256_storeu_ps(r->z,
        _mm256_add_ps(cz, _mm256_mul_ps(radius_v,
            _mm256_add_ps(_mm256_mul_ps(lx, tz), _mm256_mul_ps(ly, bz)))));
}