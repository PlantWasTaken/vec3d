#include <float.h>
#include <immintrin.h>
#include <math.h>

#include <geometry3d/intersect/cone.h>
#include <ray3d/arithmetic.h>
#include <renderer3d/scene/intersect.h>
#include <vec3d/vec3d.h>

static void cone_basis(vec3d axis, vec3d *tangent, vec3d *bitangent)
{
    const vec3d helper = (fabsf(axis.z) < 0.999f)
        ? (vec3d){0.0f, 0.0f, 1.0f}
        : (vec3d){0.0f, 1.0f, 0.0f};

    vec3d t = vec3d_cross(helper, axis);
    t = vec3d_normalize(t);
    *tangent = t;
    *bitangent = vec3d_cross(axis, t);
}

static vec3d cone_normal_at(cone3d cone, vec3d point)
{
    vec3d tangent;
    vec3d bitangent;
    cone_basis(cone.axis, &tangent, &bitangent);

    const vec3d d = vec3d_sub(point, cone.center);
    const float along = vec3d_dot(d, cone.axis);
    const float eps = 1e-4f;

    if (along <= eps) {
        return (vec3d){-cone.axis.x, -cone.axis.y, -cone.axis.z};
    }

    const vec3d radial = vec3d_sub(d, vec3d_scale(cone.axis, along));
    const vec3d radial_dir = vec3d_normalize(radial);
    const float k = cone.radius / cone.height;
    const vec3d n = vec3d_sub(radial_dir, vec3d_scale(cone.axis, k));
    return vec3d_normalize(n);
}

int scene_intersect_cones(
    const scene *s,
    ray3d ray,
    hit_record *record
) {
    int any_hit = 0;

    for (size_t i = 0; i < s->cone_count; i++) {
        const scene_cone *cone = &s->cones[i];
        float t = FLT_MAX;

        if (cone3d_intersect_ray(cone->geometry, ray, &t) && t < record->t) {
            record->hit = 1;
            record->object_type = SCENE_OBJECT_CONE;
            record->object_index = i;
            record->t = t;
            record->point = ray3d_at(ray, t);
            record->normal = cone_normal_at(cone->geometry, record->point);
            record->mat = cone->material;
            any_hit = 1;
        }
    }

    return any_hit;
}

void scene_intersect_cones_x8(
    const scene *s,
    const ray3dx8 *restrict rays,
    hit_recordx8 *restrict records
) {
    for (size_t i = 0; i < s->cone_count; i++) {
        const scene_cone *cone = &s->cones[i];

        cone3dx8 packed;
        _mm256_storeu_ps(packed.center.x, _mm256_set1_ps(cone->geometry.center.x));
        _mm256_storeu_ps(packed.center.y, _mm256_set1_ps(cone->geometry.center.y));
        _mm256_storeu_ps(packed.center.z, _mm256_set1_ps(cone->geometry.center.z));
        _mm256_storeu_ps(packed.axis.x, _mm256_set1_ps(cone->geometry.axis.x));
        _mm256_storeu_ps(packed.axis.y, _mm256_set1_ps(cone->geometry.axis.y));
        _mm256_storeu_ps(packed.axis.z, _mm256_set1_ps(cone->geometry.axis.z));
        _mm256_storeu_ps(packed.radius, _mm256_set1_ps(cone->geometry.radius));
        _mm256_storeu_ps(packed.height, _mm256_set1_ps(cone->geometry.height));

        int hit[8];
        float t[8];
        cone3dx8_intersect_ray(&packed, rays, hit, t);

        for (int lane = 0; lane < 8; lane++) {
            if (!hit[lane] || t[lane] >= records->t[lane]) continue;

            const vec3d point = {
                rays->origin.x[lane] + rays->direction.x[lane] * t[lane],
                rays->origin.y[lane] + rays->direction.y[lane] * t[lane],
                rays->origin.z[lane] + rays->direction.z[lane] * t[lane]
            };
            const vec3d normal = cone_normal_at(cone->geometry, point);

            records->hit[lane] = 1;
            records->object_type[lane] = SCENE_OBJECT_CONE;
            records->object_index[lane] = i;
            records->t[lane] = t[lane];
            records->point.x[lane] = point.x;
            records->point.y[lane] = point.y;
            records->point.z[lane] = point.z;
            records->normal.x[lane] = normal.x;
            records->normal.y[lane] = normal.y;
            records->normal.z[lane] = normal.z;
            records->mat[lane] = cone->material;
        }
    }
}
