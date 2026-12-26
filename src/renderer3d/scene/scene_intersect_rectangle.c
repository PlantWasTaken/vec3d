#include <float.h>
#include <immintrin.h>

#include <geometry3d/intersect/rectangle.h>
#include <ray3d/arithmetic.h>
#include <renderer3d/scene/intersect.h>
#include <vec3d/vec3d.h>

int scene_intersect_rectangles(
    const scene *s,
    ray3d ray,
    hit_record *record
) {
    int any_hit = 0;

    for (size_t i = 0; i < s->rectangle_count; i++) {
        const scene_rectangle *rectangle = &s->rectangles[i];
        float t = FLT_MAX;

        if (rectangle3d_intersect_ray(rectangle->geometry, ray, &t) && t < record->t) {
            vec3d normal = vec3d_normalize(vec3d_cross(rectangle->geometry.u_axis, rectangle->geometry.v_axis));

            record->hit = 1;
            record->object_type = SCENE_OBJECT_RECTANGLE;
            record->object_index = i;
            record->t = t;
            record->point = ray3d_at(ray, t);
            record->normal = normal;
            record->mat = rectangle->material;
            any_hit = 1;
        }
    }

    return any_hit;
}

void scene_intersect_rectangles_x8(
    const scene *s,
    const ray3dx8 *restrict rays,
    hit_recordx8 *restrict records
) {
    for (size_t i = 0; i < s->rectangle_count; i++) {
        const scene_rectangle *rectangle = &s->rectangles[i];
        vec3d normal = vec3d_normalize(vec3d_cross(rectangle->geometry.u_axis, rectangle->geometry.v_axis));

        rectangle3dx8 packed;
        _mm256_storeu_ps(packed.center.x, _mm256_set1_ps(rectangle->geometry.center.x));
        _mm256_storeu_ps(packed.center.y, _mm256_set1_ps(rectangle->geometry.center.y));
        _mm256_storeu_ps(packed.center.z, _mm256_set1_ps(rectangle->geometry.center.z));
        _mm256_storeu_ps(packed.u_axis.x, _mm256_set1_ps(rectangle->geometry.u_axis.x));
        _mm256_storeu_ps(packed.u_axis.y, _mm256_set1_ps(rectangle->geometry.u_axis.y));
        _mm256_storeu_ps(packed.u_axis.z, _mm256_set1_ps(rectangle->geometry.u_axis.z));
        _mm256_storeu_ps(packed.v_axis.x, _mm256_set1_ps(rectangle->geometry.v_axis.x));
        _mm256_storeu_ps(packed.v_axis.y, _mm256_set1_ps(rectangle->geometry.v_axis.y));
        _mm256_storeu_ps(packed.v_axis.z, _mm256_set1_ps(rectangle->geometry.v_axis.z));

        int hit[8];
        float t[8];
        rectangle3dx8_intersect_ray(&packed, rays, hit, t);

        for (int lane = 0; lane < 8; lane++) {
            if (!hit[lane] || t[lane] >= records->t[lane]) continue;

            records->hit[lane] = 1;
            records->object_type[lane] = SCENE_OBJECT_RECTANGLE;
            records->object_index[lane] = i;
            records->t[lane] = t[lane];
            records->point.x[lane] = rays->origin.x[lane] + rays->direction.x[lane] * t[lane];
            records->point.y[lane] = rays->origin.y[lane] + rays->direction.y[lane] * t[lane];
            records->point.z[lane] = rays->origin.z[lane] + rays->direction.z[lane] * t[lane];
            records->normal.x[lane] = normal.x;
            records->normal.y[lane] = normal.y;
            records->normal.z[lane] = normal.z;
            records->mat[lane] = rectangle->material;
        }
    }
}
