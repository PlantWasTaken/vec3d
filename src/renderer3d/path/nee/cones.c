#include "nee_internal.h"
#include <geometry3d/cone.h>
#include <vec3d/generate.h>
#include <vec3d/vec3d.h>
#include <renderer3d/random/random.h>
#include <math.h>

static vec3d cone_normal_at(cone3d cone, vec3d point)
{
    const vec3d axis = vec3d_normalize(cone.axis);
    const float half_height = cone.height * 0.5f;
    const vec3d apex = vec3d_add(cone.center, vec3d_scale(axis, half_height));
    const vec3d base_center = vec3d_sub(cone.center, vec3d_scale(axis, half_height));
    const vec3d delta = vec3d_sub(point, base_center);
    const float t = vec3d_dot(delta, axis);

    if (t <= 1e-4f) return vec3d_neg(axis);

    const vec3d v = vec3d_sub(point, apex);
    const float v_dot_axis = vec3d_dot(v, axis);
    const vec3d radial = vec3d_sub(v, vec3d_scale(axis, v_dot_axis));
    const vec3d radial_dir = vec3d_normalize(radial);
    const float k = cone.radius / cone.height;
    const vec3d n = vec3d_sub(radial_dir, vec3d_scale(axis, k));
    return vec3d_normalize(n);
}

void renderer3d_path_nee_cones(const scene *s, const hit_record *record, vec3d hit_point, vec3d normal, path *p, renderer3d_rng *rng)
{
    for (size_t i = 0; i < s->cone_count; i++) {
        const scene_cone *light = &s->cones[i];
        const color emission = light->material.emission;
        if (emission.r <= 0.0f && emission.g <= 0.0f && emission.b <= 0.0f) continue;
        if (record->object_type == SCENE_OBJECT_CONE && record->object_index == i) continue;

        const vec3d u = {renderer3d_rng_next_float(rng), renderer3d_rng_next_float(rng), renderer3d_rng_next_float(rng)};
        const vec3d light_point = cone3d_random_on_surface(light->geometry, u);
        const vec3d light_normal = cone_normal_at(light->geometry, light_point);
        renderer3d_path_nee_apply(s, hit_point, normal, p, light_point, light_normal, emission, cone3d_area(light->geometry), &record->mat);
    }
}
