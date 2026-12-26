#include <float.h>
#include <immintrin.h>

#include <geometry3d/intersect/annulus.h>
#include <ray3d/arithmetic.h>
#include <renderer3d/scene/intersect.h>

int scene_intersect_annuli(
    const scene *s,
    ray3d ray,
    hit_record *record
) {
    int any_hit = 0;

    for (size_t i = 0; i < s->annulus_count; i++) {
        const scene_annulus *annulus = &s->annuli[i];
        float t = FLT_MAX;

        if (annulus3d_intersect_ray(annulus->geometry, ray, &t) && t < record->t) {
            record->hit = 1;
            record->object_type = SCENE_OBJECT_ANNULUS;
            record->object_index = i;
            record->t = t;
            record->point = ray3d_at(ray, t);
            record->normal = annulus->geometry.normal;
            record->mat = annulus->material;
            any_hit = 1;
        }
    }

    return any_hit;
}

void scene_intersect_annuli_x8(
    const scene *s,
    const ray3dx8 *restrict rays,
    hit_recordx8 *restrict records
) {
    for (size_t i = 0; i < s->annulus_count; i++) {
        const scene_annulus *annulus = &s->annuli[i];

        annulus3dx8 packed;
        _mm256_storeu_ps(packed.center.x, _mm256_set1_ps(annulus->geometry.center.x));
        _mm256_storeu_ps(packed.center.y, _mm256_set1_ps(annulus->geometry.center.y));
        _mm256_storeu_ps(packed.center.z, _mm256_set1_ps(annulus->geometry.center.z));
        _mm256_storeu_ps(packed.normal.x, _mm256_set1_ps(annulus->geometry.normal.x));
        _mm256_storeu_ps(packed.normal.y, _mm256_set1_ps(annulus->geometry.normal.y));
        _mm256_storeu_ps(packed.normal.z, _mm256_set1_ps(annulus->geometry.normal.z));
        _mm256_storeu_ps(packed.inner_radius, _mm256_set1_ps(annulus->geometry.inner_radius));
        _mm256_storeu_ps(packed.outer_radius, _mm256_set1_ps(annulus->geometry.outer_radius));

        int hit[8];
        float t[8];
        annulus3dx8_intersect_ray(&packed, rays, hit, t);

        for (int lane = 0; lane < 8; lane++) {
            if (!hit[lane] || t[lane] >= records->t[lane]) continue;

            records->hit[lane] = 1;
            records->object_type[lane] = SCENE_OBJECT_ANNULUS;
            records->object_index[lane] = i;
            records->t[lane] = t[lane];
            records->point.x[lane] = rays->origin.x[lane] + rays->direction.x[lane] * t[lane];
            records->point.y[lane] = rays->origin.y[lane] + rays->direction.y[lane] * t[lane];
            records->point.z[lane] = rays->origin.z[lane] + rays->direction.z[lane] * t[lane];
            records->normal.x[lane] = annulus->geometry.normal.x;
            records->normal.y[lane] = annulus->geometry.normal.y;
            records->normal.z[lane] = annulus->geometry.normal.z;
            records->mat[lane] = annulus->material;
        }
    }
}
