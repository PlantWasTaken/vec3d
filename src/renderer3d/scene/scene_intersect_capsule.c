#include <float.h>
#include <immintrin.h>
#include <math.h>

#include <geometry3d/intersect/capsule.h>
#include <ray3d/arithmetic.h>
#include <renderer3d/scene/intersect.h>
#include <vec3d/vec3d.h>

static vec3d capsule_normal_at(capsule3d capsule, vec3d point)
{
    const vec3d ab = vec3d_sub(capsule.b, capsule.a);
    const float ab_len_sq = vec3d_dot(ab, ab);
    if (ab_len_sq <= 1e-12f) {
        return vec3d_normalize(vec3d_sub(point, capsule.a));
    }

    const float t = fminf(1.0f, fmaxf(0.0f, vec3d_dot(vec3d_sub(point, capsule.a), ab) / ab_len_sq));
    const vec3d closest = vec3d_add(capsule.a, vec3d_scale(ab, t));
    return vec3d_normalize(vec3d_sub(point, closest));
}

int scene_intersect_capsules(
    const scene *s,
    ray3d ray,
    hit_record *record
) {
    int any_hit = 0;

    for (size_t i = 0; i < s->capsule_count; i++) {
        const scene_capsule *capsule = &s->capsules[i];
        float t = FLT_MAX;

        if (capsule3d_intersect_ray(capsule->geometry, ray, &t) && t < record->t) {
            record->hit = 1;
            record->object_type = SCENE_OBJECT_CAPSULE;
            record->object_index = i;
            record->t = t;
            record->point = ray3d_at(ray, t);
            record->normal = capsule_normal_at(capsule->geometry, record->point);
            record->mat = capsule->material;
            any_hit = 1;
        }
    }

    return any_hit;
}

void scene_intersect_capsules_x8(
    const scene *s,
    const ray3dx8 *restrict rays,
    hit_recordx8 *restrict records
) {
    for (size_t i = 0; i < s->capsule_count; i++) {
        const scene_capsule *capsule = &s->capsules[i];

        capsule3dx8 packed;
        _mm256_storeu_ps(packed.a.x, _mm256_set1_ps(capsule->geometry.a.x));
        _mm256_storeu_ps(packed.a.y, _mm256_set1_ps(capsule->geometry.a.y));
        _mm256_storeu_ps(packed.a.z, _mm256_set1_ps(capsule->geometry.a.z));
        _mm256_storeu_ps(packed.b.x, _mm256_set1_ps(capsule->geometry.b.x));
        _mm256_storeu_ps(packed.b.y, _mm256_set1_ps(capsule->geometry.b.y));
        _mm256_storeu_ps(packed.b.z, _mm256_set1_ps(capsule->geometry.b.z));
        _mm256_storeu_ps(packed.radius, _mm256_set1_ps(capsule->geometry.radius));

        int hit[8];
        float t[8];
        capsule3dx8_intersect_ray(&packed, rays, hit, t);

        for (int lane = 0; lane < 8; lane++) {
            if (!hit[lane] || t[lane] >= records->t[lane]) continue;

            const vec3d point = {
                rays->origin.x[lane] + rays->direction.x[lane] * t[lane],
                rays->origin.y[lane] + rays->direction.y[lane] * t[lane],
                rays->origin.z[lane] + rays->direction.z[lane] * t[lane]
            };
            const vec3d normal = capsule_normal_at(capsule->geometry, point);

            records->hit[lane] = 1;
            records->object_type[lane] = SCENE_OBJECT_CAPSULE;
            records->object_index[lane] = i;
            records->t[lane] = t[lane];
            records->point.x[lane] = point.x;
            records->point.y[lane] = point.y;
            records->point.z[lane] = point.z;
            records->normal.x[lane] = normal.x;
            records->normal.y[lane] = normal.y;
            records->normal.z[lane] = normal.z;
            records->mat[lane] = capsule->material;
        }
    }
}
