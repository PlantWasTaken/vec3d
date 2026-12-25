
#include <stddef.h>

#include <renderer3d/shadow/directional.h>

#include <rt2constants.h>

int shadow_directional(
    const scene *scene,
    const hit_record *record,
    directional_light light
) {
    if (scene == NULL || record == NULL || !record->hit) {
        return 0;
    }

    const float shadow_bias = 1e-4f;

    ray3d shadow_ray = {
        .origin = {
            .x = record->point.x + record->normal.x * shadow_bias,
            .y = record->point.y + record->normal.y * shadow_bias,
            .z = record->point.z + record->normal.z * shadow_bias
        },
        .direction = {
            .x = -light.direction.x,
            .y = -light.direction.y,
            .z = -light.direction.z
        }
    };

    hit_record shadow_record;

    return scene_intersect_ray(scene, shadow_ray, &shadow_record);
}

void shadow_directional_x8(
    const scene *restrict scene,
    const hit_recordx8 *restrict records,
    const directional_lightx8 *restrict light,
    int *restrict shadowed
) {
    const float shadow_bias = 1e-4f;

    ray3dx8 shadow_rays = {0};

    /* Generate shadow rays for all eight lanes. */
    for (size_t lane = 0; lane < 8; lane++) {
        shadowed[lane] = 0;

        if (!records->hit[lane]) {
            continue;
        }

        shadow_rays.origin.x[lane] =
            records->point.x[lane] +
            records->normal.x[lane] * shadow_bias;

        shadow_rays.origin.y[lane] =
            records->point.y[lane] +
            records->normal.y[lane] * shadow_bias;

        shadow_rays.origin.z[lane] =
            records->point.z[lane] +
            records->normal.z[lane] * shadow_bias;

        shadow_rays.direction.x[lane] = -light->direction.x[lane];
        shadow_rays.direction.y[lane] = -light->direction.y[lane];
        shadow_rays.direction.z[lane] = -light->direction.z[lane];
    }

    /* Find intersections along the shadow rays. */
    hit_recordx8 shadow_records;

    scene_intersect_ray_x8(
        scene,
        &shadow_rays,
        &shadow_records
    );

    /* Mark blocked rays. */
    for (size_t lane = 0; lane < 8; lane++) {
        shadowed[lane] =
            records->hit[lane] && shadow_records.hit[lane];
    }
}
