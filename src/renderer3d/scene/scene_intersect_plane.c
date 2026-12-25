#include <float.h>
#include <immintrin.h>

#include <geometry3d/intersect/plane.h>
#include <geometry3d/plane.h>
#include <ray3d/arithmetic.h>
#include <renderer3d/scene/intersect.h>
#include <vec3d/arithmetic.h>

int scene_intersect_planes(
    const scene *s,
    ray3d ray,
    hit_record *record
) {
    int any_hit = 0;

    for (size_t i = 0; i < s->plane_count; i++) {
        float t = FLT_MAX;

        if (plane3d_intersect_ray(s->planes[i].geometry, ray, &t) &&
            t < record->t) {

            record->hit = 1;
            record->object_type = SCENE_OBJECT_PLANE;
            record->object_index = i;
            record->t = t;
            record->point = ray3d_at(ray, t);
            record->normal = s->planes[i].geometry.normal;
            record->mat = s->planes[i].material;

            any_hit = 1;
        }
    }

    return any_hit;
}

void scene_intersect_planes_x8(
    const scene *s,
    const ray3dx8 *restrict rays,
    hit_recordx8 *restrict records
) {
    for (size_t i = 0; i < s->plane_count; i++) {
        const plane3d *plane = &s->planes[i].geometry;

        vec3dx8 point;
        vec3dx8 normal;
        plane3dx8 packed_plane;

        _mm256_storeu_ps(point.x, _mm256_set1_ps(plane->point.x));
        _mm256_storeu_ps(point.y, _mm256_set1_ps(plane->point.y));
        _mm256_storeu_ps(point.z, _mm256_set1_ps(plane->point.z));

        _mm256_storeu_ps(normal.x, _mm256_set1_ps(plane->normal.x));
        _mm256_storeu_ps(normal.y, _mm256_set1_ps(plane->normal.y));
        _mm256_storeu_ps(normal.z, _mm256_set1_ps(plane->normal.z));

        plane3dx8_from_point_normal(&point, &normal, &packed_plane);

        int hit[8];
        float t[8];

        for (int lane = 0; lane < 8; lane++) {
            t[lane] = FLT_MAX;
        }

        plane3dx8_intersect_ray(&packed_plane, rays, hit, t);

        float point_t[8];

        int take[8];
        int any_hit = 0;

        for (int lane = 0; lane < 8; lane++) {
            take[lane] = hit[lane] && t[lane] < records->t[lane];
            point_t[lane] = hit[lane] ? t[lane] : 0.0f;
            any_hit |= take[lane];
        }

        if (!any_hit) {
            continue;
        }

        vec3dx8 candidate_point;
        ray3dx8_at(rays, point_t, &candidate_point);

        __m256i take_values = _mm256_loadu_si256(
            (const __m256i *)(const void *)take
        );
        
        __m256 mask = _mm256_castsi256_ps(
            _mm256_cmpgt_epi32(take_values, _mm256_setzero_si256())
        );

        __m256 old_t = _mm256_loadu_ps(records->t);
        __m256 new_t = _mm256_loadu_ps(t);

        _mm256_storeu_ps(
            records->t,
            _mm256_blendv_ps(old_t, new_t, mask)
        );

        __m256 old_x = _mm256_loadu_ps(records->point.x);
        __m256 old_y = _mm256_loadu_ps(records->point.y);
        __m256 old_z = _mm256_loadu_ps(records->point.z);

        _mm256_storeu_ps(
            records->point.x,
            _mm256_blendv_ps(old_x, _mm256_loadu_ps(candidate_point.x), mask)
        );

        _mm256_storeu_ps(
            records->point.y,
            _mm256_blendv_ps(old_y, _mm256_loadu_ps(candidate_point.y), mask)
        );

        _mm256_storeu_ps(
            records->point.z,
            _mm256_blendv_ps(old_z, _mm256_loadu_ps(candidate_point.z), mask)
        );

        __m256 old_nx = _mm256_loadu_ps(records->normal.x);
        __m256 old_ny = _mm256_loadu_ps(records->normal.y);
        __m256 old_nz = _mm256_loadu_ps(records->normal.z);

        _mm256_storeu_ps(
            records->normal.x,
            _mm256_blendv_ps(old_nx, _mm256_set1_ps(plane->normal.x), mask)
        );

        _mm256_storeu_ps(
            records->normal.y,
            _mm256_blendv_ps(old_ny, _mm256_set1_ps(plane->normal.y), mask)
        );

        _mm256_storeu_ps(
            records->normal.z,
            _mm256_blendv_ps(old_nz, _mm256_set1_ps(plane->normal.z), mask)
        );

        for (int lane = 0; lane < 8; lane++) {
            if (take[lane]) {
                records->hit[lane] = 1;
                records->object_type[lane] = SCENE_OBJECT_PLANE;
                records->object_index[lane] = i;
                records->mat[lane] = s->planes[i].material;
            }
        }
    }
}