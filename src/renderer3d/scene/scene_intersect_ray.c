#include <float.h>
#include <immintrin.h>

#include <renderer3d/scene/intersect.h>

int scene_intersect_ray(
    const scene *s,
    ray3d ray,
    hit_record *record
) {
    *record = (hit_record){0};
    record->t = FLT_MAX;

    scene_intersect_spheres(s, ray, record);
    scene_intersect_planes(s, ray, record);

    return record->hit;
}

void scene_intersect_ray_x8(
    const scene *s,
    const ray3dx8 *restrict rays,
    hit_recordx8 *restrict records
) {
    *records = (hit_recordx8){0};

    _mm256_storeu_ps(
        records->t,
        _mm256_set1_ps(FLT_MAX)
    );

    scene_intersect_spheres_x8(s, rays, records);
    scene_intersect_planes_x8(s, rays, records);
}