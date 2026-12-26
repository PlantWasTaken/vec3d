#include <float.h>
#include <immintrin.h>

#include <geometry3d/intersect/triangle.h>
#include <ray3d/arithmetic.h>
#include <renderer3d/scene/intersect.h>
#include <vec3d/vec3d.h>

int scene_intersect_triangles(
    const scene *s,
    ray3d ray,
    hit_record *record
) {
    int any_hit = 0;

    for (size_t i = 0; i < s->triangle_count; i++) {
        const scene_triangle *triangle = &s->triangles[i];
        float t = FLT_MAX;

        if (triangle3d_intersect_ray(triangle->geometry, ray, &t) && t < record->t) {
            const vec3d edge1 = vec3d_sub(triangle->geometry.b, triangle->geometry.a);
            const vec3d edge2 = vec3d_sub(triangle->geometry.c, triangle->geometry.a);
            const vec3d normal = vec3d_normalize(vec3d_cross(edge1, edge2));

            record->hit = 1;
            record->object_type = SCENE_OBJECT_TRIANGLE;
            record->object_index = i;
            record->t = t;
            record->point = ray3d_at(ray, t);
            record->normal = normal;
            record->mat = triangle->material;
            any_hit = 1;
        }
    }

    return any_hit;
}

void scene_intersect_triangles_x8(
    const scene *s,
    const ray3dx8 *restrict rays,
    hit_recordx8 *restrict records
) {
    for (size_t i = 0; i < s->triangle_count; i++) {
        const scene_triangle *triangle = &s->triangles[i];
        const vec3d edge1 = vec3d_sub(triangle->geometry.b, triangle->geometry.a);
        const vec3d edge2 = vec3d_sub(triangle->geometry.c, triangle->geometry.a);
        const vec3d normal = vec3d_normalize(vec3d_cross(edge1, edge2));

        triangle3dx8 packed;
        _mm256_storeu_ps(packed.a.x, _mm256_set1_ps(triangle->geometry.a.x));
        _mm256_storeu_ps(packed.a.y, _mm256_set1_ps(triangle->geometry.a.y));
        _mm256_storeu_ps(packed.a.z, _mm256_set1_ps(triangle->geometry.a.z));
        _mm256_storeu_ps(packed.b.x, _mm256_set1_ps(triangle->geometry.b.x));
        _mm256_storeu_ps(packed.b.y, _mm256_set1_ps(triangle->geometry.b.y));
        _mm256_storeu_ps(packed.b.z, _mm256_set1_ps(triangle->geometry.b.z));
        _mm256_storeu_ps(packed.c.x, _mm256_set1_ps(triangle->geometry.c.x));
        _mm256_storeu_ps(packed.c.y, _mm256_set1_ps(triangle->geometry.c.y));
        _mm256_storeu_ps(packed.c.z, _mm256_set1_ps(triangle->geometry.c.z));

        int hit[8];
        float t[8];
        triangle3dx8_intersect_ray(&packed, rays, hit, t);

        for (int lane = 0; lane < 8; lane++) {
            if (!hit[lane] || t[lane] >= records->t[lane]) continue;

            records->hit[lane] = 1;
            records->object_type[lane] = SCENE_OBJECT_TRIANGLE;
            records->object_index[lane] = i;
            records->t[lane] = t[lane];
            records->point.x[lane] = rays->origin.x[lane] + rays->direction.x[lane] * t[lane];
            records->point.y[lane] = rays->origin.y[lane] + rays->direction.y[lane] * t[lane];
            records->point.z[lane] = rays->origin.z[lane] + rays->direction.z[lane] * t[lane];
            records->normal.x[lane] = normal.x;
            records->normal.y[lane] = normal.y;
            records->normal.z[lane] = normal.z;
            records->mat[lane] = triangle->material;
        }
    }
}
