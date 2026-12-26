#include "nee_internal.h"
#include <geometry3d/cylinder.h>
#include <vec3d/generate.h>
#include <vec3d/vec3d.h>
#include <renderer3d/random/random.h>
#include <math.h>

static vec3d cylinder_normal_at(cylinder3d cylinder, vec3d point)
{
    const vec3d axis = vec3d_normalize(cylinder.axis);
    const vec3d delta = vec3d_sub(point, cylinder.center);
    const float t = vec3d_dot(delta, axis);
    const float half_height = cylinder.height * 0.5f;

    if (t >= half_height - 1e-4f) return axis;
    if (t <= -half_height + 1e-4f) return vec3d_neg(axis);

    const vec3d radial = vec3d_sub(delta, vec3d_scale(axis, t));
    return vec3d_normalize(radial);
}

void renderer3d_path_nee_cylinders(const scene *s, const hit_record *record, vec3d hit_point, vec3d normal, path *p, renderer3d_rng *rng)
{
    for (size_t i = 0; i < s->cylinder_count; i++) {
        const scene_cylinder *light = &s->cylinders[i];
        const color emission = light->material.emission;
        if (emission.r <= 0.0f && emission.g <= 0.0f && emission.b <= 0.0f) continue;
        if (record->object_type == SCENE_OBJECT_CYLINDER && record->object_index == i) continue;

        const vec3d u = {renderer3d_rng_next_float(rng), renderer3d_rng_next_float(rng), renderer3d_rng_next_float(rng)};
        const vec3d light_point = cylinder3d_random_on_surface(light->geometry, u);
        const vec3d light_normal = cylinder_normal_at(light->geometry, light_point);
        renderer3d_path_nee_apply(s, hit_point, normal, p, light_point, light_normal, emission, cylinder3d_area(light->geometry), &record->mat);
    }
}
