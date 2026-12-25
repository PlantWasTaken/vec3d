#include <float.h>
#include <immintrin.h>

#include <geometry3d/intersect/sphere.h>
#include <geometry3d/sphere.h>
#include <ray3d/arithmetic.h>
#include <renderer3d/scene/intersect.h>

int scene_intersect_spheres(
    const scene *s,
    ray3d ray,
    hit_record *record
) {
    int any_hit = 0;

    for (size_t i = 0; i < s->sphere_count; i++) {
        const scene_sphere *sphere = &s->spheres[i];

        float t = FLT_MAX;

        if (sphere3d_intersect_ray(sphere->geometry, ray, &t) &&
            t < record->t) {

            record->hit = 1;
            record->object_type = SCENE_OBJECT_SPHERE;
            record->object_index = i;
            record->t = t;
            record->point = ray3d_at(ray, t);
            record->normal = sphere3d_surface_normal_at(
                sphere->geometry,
                record->point
            );
            record->mat = sphere->material;

            any_hit = 1;
        }
    }

    return any_hit;
}

void scene_intersect_spheres_x8(
    const scene *s,
    const ray3dx8 *restrict rays,
    hit_recordx8 *restrict records
) {
    for (size_t i = 0; i < s->sphere_count; i++) {
        const scene_sphere *sphere = &s->spheres[i];

        sphere3dx8 packed_sphere;

        _mm256_storeu_ps(
            packed_sphere.center.x,
            _mm256_set1_ps(sphere->geometry.center.x)
        );

        _mm256_storeu_ps(
            packed_sphere.center.y,
            _mm256_set1_ps(sphere->geometry.center.y)
        );

        _mm256_storeu_ps(
            packed_sphere.center.z,
            _mm256_set1_ps(sphere->geometry.center.z)
        );

        _mm256_storeu_ps(
            packed_sphere.radius,
            _mm256_set1_ps(sphere->geometry.radius)
        );

        int hit[8] = {0};
        float t[8] = {0};

        sphere3dx8_intersect_ray(
            &packed_sphere,
            rays,
            hit,
            t
        );

        int take[8];
        float any_take[8];
        int any_hit = 0;

        for (int lane = 0; lane < 8; lane++) {
            take[lane] = hit[lane] && t[lane] < records->t[lane];
            any_take[lane] = take[lane] ? 1.0f : 0.0f;
            any_hit |= take[lane];
        }

        if (!any_hit) {
            continue;
        }

        vec3dx8 candidate_point;
        vec3dx8 candidate_normal;

        ray3dx8_at(rays, t, &candidate_point);

        sphere3dx8_surface_normal_at(
            &packed_sphere,
            &candidate_point,
            &candidate_normal
        );

        const __m256 mask = _mm256_cmp_ps(
            _mm256_loadu_ps(any_take),
            _mm256_setzero_ps(),
            _CMP_NEQ_OQ
        );

        #define BLEND_FIELD(field, candidate) \
            _mm256_storeu_ps( \
                records->field, \
                _mm256_blendv_ps( \
                    _mm256_loadu_ps(records->field), \
                    _mm256_loadu_ps(candidate), \
                    mask \
                ) \
            )

        _mm256_storeu_ps(
            records->t,
            _mm256_blendv_ps(
                _mm256_loadu_ps(records->t),
                _mm256_loadu_ps(t),
                mask
            )
        );

        BLEND_FIELD(point.x, candidate_point.x);
        BLEND_FIELD(point.y, candidate_point.y);
        BLEND_FIELD(point.z, candidate_point.z);

        BLEND_FIELD(normal.x, candidate_normal.x);
        BLEND_FIELD(normal.y, candidate_normal.y);
        BLEND_FIELD(normal.z, candidate_normal.z);

        #undef BLEND_FIELD

        for (int lane = 0; lane < 8; lane++) {
            if (take[lane]) {
                records->hit[lane] = 1;
                records->object_type[lane] = SCENE_OBJECT_SPHERE;
                records->object_index[lane] = i;
                records->mat[lane] = sphere->material;
            }
        }
    }
}