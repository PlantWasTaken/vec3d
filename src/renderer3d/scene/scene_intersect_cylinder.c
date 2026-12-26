#include <float.h>
#include <immintrin.h>
#include <math.h>

#include <geometry3d/intersect/cylinder.h>
#include <ray3d/arithmetic.h>
#include <renderer3d/scene/intersect.h>
#include <vec3d/vec3d.h>

static void cylinder_basis(vec3d axis, vec3d *tangent, vec3d *bitangent)
{
    const vec3d helper = (fabsf(axis.z) < 0.999f)
        ? (vec3d){0.0f, 0.0f, 1.0f}
        : (vec3d){0.0f, 1.0f, 0.0f};

    vec3d t = vec3d_cross(helper, axis);
    t = vec3d_normalize(t);
    *tangent = t;
    *bitangent = vec3d_cross(axis, t);
}

static vec3d cylinder_normal_at(cylinder3d cylinder, vec3d point)
{
    vec3d tangent;
    vec3d bitangent;
    cylinder_basis(cylinder.axis, &tangent, &bitangent);

    const vec3d d = vec3d_sub(point, cylinder.center);
    const float along = vec3d_dot(d, cylinder.axis);
    const float half_h = cylinder.height * 0.5f;
    const float eps = 1e-4f;

    if (along >= half_h - eps) return cylinder.axis;
    if (along <= -half_h + eps) return (vec3d){-cylinder.axis.x, -cylinder.axis.y, -cylinder.axis.z};

    const vec3d radial = vec3d_sub(d, vec3d_scale(cylinder.axis, along));
    return vec3d_normalize(radial);
}

int scene_intersect_cylinders(
    const scene *s,
    ray3d ray,
    hit_record *record
) {
    int any_hit = 0;

    for (size_t i = 0; i < s->cylinder_count; i++) {
        const scene_cylinder *cylinder = &s->cylinders[i];
        float t = FLT_MAX;

        if (cylinder3d_intersect_ray(cylinder->geometry, ray, &t) && t < record->t) {
            record->hit = 1;
            record->object_type = SCENE_OBJECT_CYLINDER;
            record->object_index = i;
            record->t = t;
            record->point = ray3d_at(ray, t);
            record->normal = cylinder_normal_at(cylinder->geometry, record->point);
            record->mat = cylinder->material;
            any_hit = 1;
        }
    }

    return any_hit;
}

void scene_intersect_cylinders_x8(
    const scene *s,
    const ray3dx8 *restrict rays,
    hit_recordx8 *restrict records
) {
    for (size_t i = 0; i < s->cylinder_count; i++) {
        const scene_cylinder *cylinder = &s->cylinders[i];

        cylinder3dx8 packed;
        _mm256_storeu_ps(packed.center.x, _mm256_set1_ps(cylinder->geometry.center.x));
        _mm256_storeu_ps(packed.center.y, _mm256_set1_ps(cylinder->geometry.center.y));
        _mm256_storeu_ps(packed.center.z, _mm256_set1_ps(cylinder->geometry.center.z));
        _mm256_storeu_ps(packed.axis.x, _mm256_set1_ps(cylinder->geometry.axis.x));
        _mm256_storeu_ps(packed.axis.y, _mm256_set1_ps(cylinder->geometry.axis.y));
        _mm256_storeu_ps(packed.axis.z, _mm256_set1_ps(cylinder->geometry.axis.z));
        _mm256_storeu_ps(packed.radius, _mm256_set1_ps(cylinder->geometry.radius));
        _mm256_storeu_ps(packed.height, _mm256_set1_ps(cylinder->geometry.height));

        int hit[8];
        float t[8];
        cylinder3dx8_intersect_ray(&packed, rays, hit, t);

        for (int lane = 0; lane < 8; lane++) {
            if (!hit[lane] || t[lane] >= records->t[lane]) continue;

            const vec3d point = {
                rays->origin.x[lane] + rays->direction.x[lane] * t[lane],
                rays->origin.y[lane] + rays->direction.y[lane] * t[lane],
                rays->origin.z[lane] + rays->direction.z[lane] * t[lane]
            };
            const vec3d normal = cylinder_normal_at(cylinder->geometry, point);

            records->hit[lane] = 1;
            records->object_type[lane] = SCENE_OBJECT_CYLINDER;
            records->object_index[lane] = i;
            records->t[lane] = t[lane];
            records->point.x[lane] = point.x;
            records->point.y[lane] = point.y;
            records->point.z[lane] = point.z;
            records->normal.x[lane] = normal.x;
            records->normal.y[lane] = normal.y;
            records->normal.z[lane] = normal.z;
            records->mat[lane] = cylinder->material;
        }
    }
}
