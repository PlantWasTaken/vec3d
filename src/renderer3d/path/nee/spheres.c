#include "nee_internal.h"
#include <geometry3d/sphere.h>
#include <vec3d/generate.h>
#include <vec3d/vec3d.h>
#include <renderer3d/random/random.h>

void renderer3d_path_nee_spheres(const scene *s, const hit_record *record, vec3d hit_point, vec3d normal, path *p, renderer3d_rng *rng)
{
    for (size_t i = 0; i < s->sphere_count; i++) {
        const scene_sphere *light = &s->spheres[i];
        const color emission = light->material.emission;
        if (emission.r <= 0.0f && emission.g <= 0.0f && emission.b <= 0.0f) continue;
        if (record->object_type == SCENE_OBJECT_SPHERE && record->object_index == i) continue;

        const vec3d u = {renderer3d_rng_next_float(rng), renderer3d_rng_next_float(rng), renderer3d_rng_next_float(rng)};
        const vec3d light_point = sphere3d_random_on_surface(light->geometry, u);
        const vec3d light_normal = vec3d_normalize(vec3d_sub(light_point, light->geometry.center));
        const float area = sphere3d_area(light->geometry);
        renderer3d_path_nee_apply(s, hit_point, normal, p, light_point, light_normal, emission, area, &record->mat);
    }
}
