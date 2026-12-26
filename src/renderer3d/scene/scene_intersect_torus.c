#include <float.h>
#include <immintrin.h>
#include <math.h>

#include <geometry3d/intersect/torus.h>
#include <ray3d/arithmetic.h>
#include <renderer3d/scene/intersect.h>
#include <vec3d/vec3d.h>

static vec3d torus_normal_at(torus3d torus, vec3d point)
{
    const vec3d d = vec3d_sub(point, torus.center);
    const float y = vec3d_dot(d, torus.axis);
    const vec3d radial = vec3d_sub(d, vec3d_scale(torus.axis, y));
    const float radial_len = sqrtf(vec3d_dot(radial, radial));
    const float inv = (radial_len > 1e-8f) ? (1.0f / radial_len) : 0.0f;
    const vec3d ring_dir = vec3d_scale(radial, inv);
    const vec3d ring_center = vec3d_add(torus.center, vec3d_scale(ring_dir, torus.radius));
    return vec3d_normalize(vec3d_sub(point, ring_center));
}

int scene_intersect_tori(
    const scene *s,
    ray3d ray,
    hit_record *record
) {
    int any_hit = 0;

    for (size_t i = 0; i < s->torus_count; i++) {
        const scene_torus *torus = &s->tori[i];
        float t = FLT_MAX;

        if (torus3d_intersect_ray(torus->geometry, ray, &t) && t < record->t) {
            record->hit = 1;
            record->object_type = SCENE_OBJECT_TORUS;
            record->object_index = i;
            record->t = t;
            record->point = ray3d_at(ray, t);
            record->normal = torus_normal_at(torus->geometry, record->point);
            record->mat = torus->material;
            any_hit = 1;
        }
    }

    return any_hit;
}

void scene_intersect_tori_x8(
    const scene *s,
    const ray3dx8 *restrict rays,
    hit_recordx8 *restrict records
) {
    for (size_t i = 0; i < s->torus_count; i++) {
        const scene_torus *torus = &s->tori[i];

        torus3dx8 packed;
        _mm256_storeu_ps(packed.center.x, _mm256_set1_ps(torus->geometry.center.x));
        _mm256_storeu_ps(packed.center.y, _mm256_set1_ps(torus->geometry.center.y));
        _mm256_storeu_ps(packed.center.z, _mm256_set1_ps(torus->geometry.center.z));
        _mm256_storeu_ps(packed.axis.x, _mm256_set1_ps(torus->geometry.axis.x));
        _mm256_storeu_ps(packed.axis.y, _mm256_set1_ps(torus->geometry.axis.y));
        _mm256_storeu_ps(packed.axis.z, _mm256_set1_ps(torus->geometry.axis.z));
        _mm256_storeu_ps(packed.radius, _mm256_set1_ps(torus->geometry.radius));
        _mm256_storeu_ps(packed.minor_radius, _mm256_set1_ps(torus->geometry.minor_radius));

        int hit[8];
        float t[8];
        torus3dx8_intersect_ray(&packed, rays, hit, t);

        for (int lane = 0; lane < 8; lane++) {
            if (!hit[lane] || t[lane] >= records->t[lane]) continue;

            const vec3d point = {
                rays->origin.x[lane] + rays->direction.x[lane] * t[lane],
                rays->origin.y[lane] + rays->direction.y[lane] * t[lane],
                rays->origin.z[lane] + rays->direction.z[lane] * t[lane]
            };
            const vec3d normal = torus_normal_at(torus->geometry, point);

            records->hit[lane] = 1;
            records->object_type[lane] = SCENE_OBJECT_TORUS;
            records->object_index[lane] = i;
            records->t[lane] = t[lane];
            records->point.x[lane] = point.x;
            records->point.y[lane] = point.y;
            records->point.z[lane] = point.z;
            records->normal.x[lane] = normal.x;
            records->normal.y[lane] = normal.y;
            records->normal.z[lane] = normal.z;
            records->mat[lane] = torus->material;
        }
    }
}
