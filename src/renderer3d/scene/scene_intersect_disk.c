#include <float.h>
#include <immintrin.h>

#include <geometry3d/intersect/disk.h>
#include <ray3d/arithmetic.h>
#include <renderer3d/scene/intersect.h>

int scene_intersect_disks(
    const scene *s,
    ray3d ray,
    hit_record *record
) {
    int any_hit = 0;

    for (size_t i = 0; i < s->disk_count; i++) {
        const scene_disk *disk = &s->disks[i];
        float t = FLT_MAX;

        if (disk3d_intersect_ray(disk->geometry, ray, &t) && t < record->t) {
            record->hit = 1;
            record->object_type = SCENE_OBJECT_DISK;
            record->object_index = i;
            record->t = t;
            record->point = ray3d_at(ray, t);
            record->normal = disk->geometry.normal;
            record->mat = disk->material;
            any_hit = 1;
        }
    }

    return any_hit;
}

void scene_intersect_disks_x8(
    const scene *s,
    const ray3dx8 *restrict rays,
    hit_recordx8 *restrict records
) {
    for (size_t i = 0; i < s->disk_count; i++) {
        const scene_disk *disk = &s->disks[i];

        disk3dx8 packed;
        _mm256_storeu_ps(packed.center.x, _mm256_set1_ps(disk->geometry.center.x));
        _mm256_storeu_ps(packed.center.y, _mm256_set1_ps(disk->geometry.center.y));
        _mm256_storeu_ps(packed.center.z, _mm256_set1_ps(disk->geometry.center.z));
        _mm256_storeu_ps(packed.normal.x, _mm256_set1_ps(disk->geometry.normal.x));
        _mm256_storeu_ps(packed.normal.y, _mm256_set1_ps(disk->geometry.normal.y));
        _mm256_storeu_ps(packed.normal.z, _mm256_set1_ps(disk->geometry.normal.z));
        _mm256_storeu_ps(packed.radius, _mm256_set1_ps(disk->geometry.radius));

        int hit[8];
        float t[8];
        disk3dx8_intersect_ray(&packed, rays, hit, t);

        for (int lane = 0; lane < 8; lane++) {
            if (!hit[lane] || t[lane] >= records->t[lane]) continue;

            records->hit[lane] = 1;
            records->object_type[lane] = SCENE_OBJECT_DISK;
            records->object_index[lane] = i;
            records->t[lane] = t[lane];
            records->point.x[lane] = rays->origin.x[lane] + rays->direction.x[lane] * t[lane];
            records->point.y[lane] = rays->origin.y[lane] + rays->direction.y[lane] * t[lane];
            records->point.z[lane] = rays->origin.z[lane] + rays->direction.z[lane] * t[lane];
            records->normal.x[lane] = disk->geometry.normal.x;
            records->normal.y[lane] = disk->geometry.normal.y;
            records->normal.z[lane] = disk->geometry.normal.z;
            records->mat[lane] = disk->material;
        }
    }
}
