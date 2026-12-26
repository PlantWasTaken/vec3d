#include "nee_internal.h"
#include <geometry3d/capsule.h>
#include <vec3d/generate.h>
#include <vec3d/vec3d.h>
#include <renderer3d/random/random.h>
#include <math.h>

static vec3d capsule_normal_at(capsule3d capsule, vec3d point)
{
    const vec3d ab = vec3d_sub(capsule.b, capsule.a);
    const float ab_len_sq = vec3d_dot(ab, ab);
    float t = 0.0f;
    if (ab_len_sq > 0.0f) {
        t = vec3d_dot(vec3d_sub(point, capsule.a), ab) / ab_len_sq;
        if (t < 0.0f) t = 0.0f;
        if (t > 1.0f) t = 1.0f;
    }
    const vec3d closest = vec3d_add(capsule.a, vec3d_scale(ab, t));
    return vec3d_normalize(vec3d_sub(point, closest));
}

void renderer3d_path_nee_capsules(const scene *s, const hit_record *record, vec3d hit_point, vec3d normal, path *p, renderer3d_rng *rng)
{
    for (size_t i = 0; i < s->capsule_count; i++) {
        const scene_capsule *light = &s->capsules[i];
        const color emission = light->material.emission;
        if (emission.r <= 0.0f && emission.g <= 0.0f && emission.b <= 0.0f) continue;
        if (record->object_type == SCENE_OBJECT_CAPSULE && record->object_index == i) continue;

        const vec3d u = {renderer3d_rng_next_float(rng), renderer3d_rng_next_float(rng), renderer3d_rng_next_float(rng)};
        const vec3d light_point = capsule3d_random_on_surface(light->geometry, u);
        const vec3d light_normal = capsule_normal_at(light->geometry, light_point);
        renderer3d_path_nee_apply(s, hit_point, normal, p, light_point, light_normal, emission, capsule3d_area(light->geometry), &record->mat);
    }
}
