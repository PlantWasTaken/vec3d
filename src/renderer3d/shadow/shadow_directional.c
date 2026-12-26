
#include <immintrin.h>

#include <renderer3d/shadow/directional.h>
#include <renderer3d/scene/intersect.h>

#include <vec3d/vec3d.h>

int shadow_directional(const scene *s, const hit_record *record, directional_light light) {
    if (s == NULL || record == NULL || !record->hit) {
        return 0;
    }

    const float shadow_bias = 1e-4f;

    vec3d light_direction = vec3d_neg(light.direction);
    vec3d offset_normal = record->normal;

    if (vec3d_dot(offset_normal, light_direction) < 0.0f) {
        offset_normal = vec3d_neg(offset_normal);
    }

    ray3d shadow_ray = {
        .origin = vec3d_add(
            record->point,
            vec3d_scale(offset_normal, shadow_bias)
        ),
        .direction = light_direction
    };

    hit_record shadow_record;

    return scene_intersect_ray(s, shadow_ray, &shadow_record);
}

void shadow_directional_x8(
    const scene *restrict s,
    const hit_recordx8 *restrict records,
    const directional_lightx8 *restrict light,
    int *restrict shadowed
) {
    const __m256 bias = _mm256_set1_ps(1e-4f);
    const __m256 zero = _mm256_setzero_ps();

    __m256 nx = _mm256_loadu_ps(records->normal.x);
    __m256 ny = _mm256_loadu_ps(records->normal.y);
    __m256 nz = _mm256_loadu_ps(records->normal.z);

    __m256 px = _mm256_loadu_ps(records->point.x);
    __m256 py = _mm256_loadu_ps(records->point.y);
    __m256 pz = _mm256_loadu_ps(records->point.z);

    __m256 ldx = _mm256_loadu_ps(light->direction.x);
    __m256 ldy = _mm256_loadu_ps(light->direction.y);
    __m256 ldz = _mm256_loadu_ps(light->direction.z);

    /* Direction from the surface toward the light. */
    ldx = _mm256_sub_ps(zero, ldx);
    ldy = _mm256_sub_ps(zero, ldy);
    ldz = _mm256_sub_ps(zero, ldz);

    /* Orient each normal toward its corresponding light. */
    __m256 dot = _mm256_add_ps(
        _mm256_add_ps(
            _mm256_mul_ps(nx, ldx),
            _mm256_mul_ps(ny, ldy)
        ),
        _mm256_mul_ps(nz, ldz)
    );

    __m256 flip = _mm256_cmp_ps(dot, zero, _CMP_LT_OQ);

    nx = _mm256_blendv_ps(nx, _mm256_sub_ps(zero, nx), flip);
    ny = _mm256_blendv_ps(ny, _mm256_sub_ps(zero, ny), flip);
    nz = _mm256_blendv_ps(nz, _mm256_sub_ps(zero, nz), flip);

    /* Offset the shadow-ray origins toward the light. */
    ray3dx8 shadow_rays;

    _mm256_storeu_ps(
        shadow_rays.origin.x,
        _mm256_add_ps(px, _mm256_mul_ps(nx, bias))
    );

    _mm256_storeu_ps(
        shadow_rays.origin.y,
        _mm256_add_ps(py, _mm256_mul_ps(ny, bias))
    );

    _mm256_storeu_ps(
        shadow_rays.origin.z,
        _mm256_add_ps(pz, _mm256_mul_ps(nz, bias))
    );

    _mm256_storeu_ps(shadow_rays.direction.x, ldx);
    _mm256_storeu_ps(shadow_rays.direction.y, ldy);
    _mm256_storeu_ps(shadow_rays.direction.z, ldz);

    hit_recordx8 shadow_records;

    scene_intersect_ray_x8(s, &shadow_rays, &shadow_records);

    for (size_t lane = 0; lane < 8; lane++) {
        shadowed[lane] =
            records->hit[lane] != 0 &&
            shadow_records.hit[lane] != 0;
    }
}
