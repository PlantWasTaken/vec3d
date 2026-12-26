#include "nee_internal.h"
#include <geometry3d/torus.h>
#include <vec3d/generate.h>
#include <vec3d/vec3d.h>
#include <renderer3d/random/random.h>
#include <math.h>

static void torus_basis(vec3d axis, vec3d *tangent, vec3d *bitangent)
{
    const vec3d helper = (fabsf(axis.z) < 0.999f) ? (vec3d){0.0f, 0.0f, 1.0f} : (vec3d){0.0f, 1.0f, 0.0f};
    vec3d t = vec3d_cross(helper, axis);
    const float len = sqrtf(vec3d_dot(t, t));
    t = (len > 0.0f) ? vec3d_scale(t, 1.0f / len) : (vec3d){1.0f, 0.0f, 0.0f};
    *tangent = t;
    *bitangent = vec3d_cross(axis, t);
}

static vec3d torus_normal_at(torus3d torus, vec3d point)
{
    vec3d tangent;
    vec3d bitangent;
    torus_basis(torus.axis, &tangent, &bitangent);

    const vec3d d = vec3d_sub(point, torus.center);
    const float x = vec3d_dot(d, tangent);
    const float y = vec3d_dot(d, bitangent);
    const float inv = 1.0f / sqrtf(x * x + y * y + 1e-20f);
    const vec3d ring_center = vec3d_add(
        torus.center,
        vec3d_add(vec3d_scale(tangent, x * inv * torus.radius), vec3d_scale(bitangent, y * inv * torus.radius))
    );
    return vec3d_normalize(vec3d_sub(point, ring_center));
}

void renderer3d_path_nee_tori(const scene *s, const hit_record *record, vec3d hit_point, vec3d normal, path *p, renderer3d_rng *rng)
{
    for (size_t i = 0; i < s->torus_count; i++) {
        const scene_torus *light = &s->tori[i];
        const color emission = light->material.emission;
        if (emission.r <= 0.0f && emission.g <= 0.0f && emission.b <= 0.0f) continue;
        if (record->object_type == SCENE_OBJECT_TORUS && record->object_index == i) continue;

        const vec3d u = {renderer3d_rng_next_float(rng), renderer3d_rng_next_float(rng), 0.0f};
        const vec3d light_point = torus3d_random_on_surface(light->geometry, u);
        const vec3d light_normal = torus_normal_at(light->geometry, light_point);
        const vec3d axis = vec3d_normalize(light->geometry.axis);
        const vec3d from_center = vec3d_sub(light_point, light->geometry.center);
        const vec3d planar = vec3d_sub(
            from_center,
            vec3d_scale(axis, vec3d_dot(from_center, axis))
        );
        const float radial = sqrtf(vec3d_dot(planar, planar));
        const float equivalent_area = light->geometry.radius > 0.0f
            ? torus3d_area(light->geometry) * radial / light->geometry.radius
            : 0.0f;
        renderer3d_path_nee_apply(
            s,
            hit_point,
            normal,
            p,
            light_point,
            light_normal,
            emission,
            equivalent_area,
            &record->mat
        );
    }
}
