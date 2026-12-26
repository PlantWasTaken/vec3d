#include "nee_internal.h"
#include <geometry3d/annulus.h>
#include <vec3d/generate.h>
#include <renderer3d/random/random.h>

void renderer3d_path_nee_annuli(const scene *s, const hit_record *record, vec3d hit_point, vec3d normal, path *p, renderer3d_rng *rng)
{
    for (size_t i = 0; i < s->annulus_count; i++) {
        const scene_annulus *light = &s->annuli[i];
        const color emission = light->material.emission;
        if (emission.r <= 0.0f && emission.g <= 0.0f && emission.b <= 0.0f) continue;
        if (record->object_type == SCENE_OBJECT_ANNULUS && record->object_index == i) continue;

        const vec3d u = {renderer3d_rng_next_float(rng), renderer3d_rng_next_float(rng), 0.0f};
        const vec3d light_point = annulus3d_random_on_surface(light->geometry, u);
        renderer3d_path_nee_apply(s, hit_point, normal, p, light_point, light->geometry.normal, emission, annulus3d_area(light->geometry), &record->mat);
    }
}
