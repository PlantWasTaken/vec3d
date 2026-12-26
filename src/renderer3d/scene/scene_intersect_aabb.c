#include <float.h>
#include <immintrin.h>
#include <math.h>

#include <geometry3d/intersect/aabb.h>
#include <ray3d/arithmetic.h>
#include <renderer3d/scene/intersect.h>

static vec3d aabb_normal_at(aabb3d box, vec3d point)
{
    const float eps = 1e-4f;
    const float dx_min = fabsf(point.x - box.min.x);
    const float dx_max = fabsf(point.x - box.max.x);
    const float dy_min = fabsf(point.y - box.min.y);
    const float dy_max = fabsf(point.y - box.max.y);
    const float dz_min = fabsf(point.z - box.min.z);
    const float dz_max = fabsf(point.z - box.max.z);

    if (dx_min <= eps) return (vec3d){-1.0f, 0.0f, 0.0f};
    if (dx_max <= eps) return (vec3d){ 1.0f, 0.0f, 0.0f};
    if (dy_min <= eps) return (vec3d){0.0f, -1.0f, 0.0f};
    if (dy_max <= eps) return (vec3d){0.0f,  1.0f, 0.0f};
    if (dz_min <= eps) return (vec3d){0.0f, 0.0f, -1.0f};
    if (dz_max <= eps) return (vec3d){0.0f, 0.0f,  1.0f};

    /* Fallback: pick closest face */
    float best = dx_min;
    vec3d n = (vec3d){-1.0f, 0.0f, 0.0f};
    if (dx_max < best) { best = dx_max; n = (vec3d){1.0f, 0.0f, 0.0f}; }
    if (dy_min < best) { best = dy_min; n = (vec3d){0.0f, -1.0f, 0.0f}; }
    if (dy_max < best) { best = dy_max; n = (vec3d){0.0f, 1.0f, 0.0f}; }
    if (dz_min < best) { best = dz_min; n = (vec3d){0.0f, 0.0f, -1.0f}; }
    if (dz_max < best) { n = (vec3d){0.0f, 0.0f, 1.0f}; }
    return n;
}

int scene_intersect_aabbs(
    const scene *s,
    ray3d ray,
    hit_record *record
) {
    int any_hit = 0;

    for (size_t i = 0; i < s->aabb_count; i++) {
        const scene_aabb *box = &s->aabbs[i];
        float t = FLT_MAX;

        if (aabb3d_intersect_ray(box->geometry, ray, &t) && t < record->t) {
            record->hit = 1;
            record->object_type = SCENE_OBJECT_AABB;
            record->object_index = i;
            record->t = t;
            record->point = ray3d_at(ray, t);
            record->normal = aabb_normal_at(box->geometry, record->point);
            record->mat = box->material;
            any_hit = 1;
        }
    }

    return any_hit;
}

void scene_intersect_aabbs_x8(
    const scene *s,
    const ray3dx8 *restrict rays,
    hit_recordx8 *restrict records
) {
    for (size_t i = 0; i < s->aabb_count; i++) {
        const scene_aabb *box = &s->aabbs[i];

        aabb3dx8 packed;
        _mm256_storeu_ps(packed.min.x, _mm256_set1_ps(box->geometry.min.x));
        _mm256_storeu_ps(packed.min.y, _mm256_set1_ps(box->geometry.min.y));
        _mm256_storeu_ps(packed.min.z, _mm256_set1_ps(box->geometry.min.z));
        _mm256_storeu_ps(packed.max.x, _mm256_set1_ps(box->geometry.max.x));
        _mm256_storeu_ps(packed.max.y, _mm256_set1_ps(box->geometry.max.y));
        _mm256_storeu_ps(packed.max.z, _mm256_set1_ps(box->geometry.max.z));

        int hit[8];
        float t[8];
        aabb3dx8_intersect_ray(&packed, rays, hit, t);

        for (int lane = 0; lane < 8; lane++) {
            if (!hit[lane] || t[lane] >= records->t[lane]) continue;

            const vec3d point = {
                rays->origin.x[lane] + rays->direction.x[lane] * t[lane],
                rays->origin.y[lane] + rays->direction.y[lane] * t[lane],
                rays->origin.z[lane] + rays->direction.z[lane] * t[lane]
            };
            const vec3d normal = aabb_normal_at(box->geometry, point);

            records->hit[lane] = 1;
            records->object_type[lane] = SCENE_OBJECT_AABB;
            records->object_index[lane] = i;
            records->t[lane] = t[lane];
            records->point.x[lane] = point.x;
            records->point.y[lane] = point.y;
            records->point.z[lane] = point.z;
            records->normal.x[lane] = normal.x;
            records->normal.y[lane] = normal.y;
            records->normal.z[lane] = normal.z;
            records->mat[lane] = box->material;
        }
    }
}
