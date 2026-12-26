#include "nee_internal.h"
#include <geometry3d/aabb.h>
#include <vec3d/generate.h>
#include <renderer3d/random/random.h>
#include <math.h>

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

    float best = dx_min;
    vec3d n = (vec3d){-1.0f, 0.0f, 0.0f};
    if (dx_max < best) { best = dx_max; n = (vec3d){1.0f, 0.0f, 0.0f}; }
    if (dy_min < best) { best = dy_min; n = (vec3d){0.0f, -1.0f, 0.0f}; }
    if (dy_max < best) { best = dy_max; n = (vec3d){0.0f, 1.0f, 0.0f}; }
    if (dz_min < best) { best = dz_min; n = (vec3d){0.0f, 0.0f, -1.0f}; }
    if (dz_max < best) { n = (vec3d){0.0f, 0.0f, 1.0f}; }
    return n;
}

void renderer3d_path_nee_aabbs(const scene *s, const hit_record *record, vec3d hit_point, vec3d normal, path *p, renderer3d_rng *rng)
{
    for (size_t i = 0; i < s->aabb_count; i++) {
        const scene_aabb *light = &s->aabbs[i];
        const color emission = light->material.emission;
        if (emission.r <= 0.0f && emission.g <= 0.0f && emission.b <= 0.0f) continue;
        if (record->object_type == SCENE_OBJECT_AABB && record->object_index == i) continue;

        const vec3d u = {renderer3d_rng_next_float(rng), renderer3d_rng_next_float(rng), renderer3d_rng_next_float(rng)};
        const vec3d light_point = aabb3d_random_on_surface(light->geometry, u);
        const vec3d light_normal = aabb_normal_at(light->geometry, light_point);
        renderer3d_path_nee_apply(s, hit_point, normal, p, light_point, light_normal, emission, aabb3d_area(light->geometry), &record->mat);
    }
}
