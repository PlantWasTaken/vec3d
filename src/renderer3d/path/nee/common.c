#include "nee_internal.h"
#include <renderer3d/scene/intersect.h>
#include <ray3d/arithmetic.h>
#include <vec3d/vec3d.h>
#include <rt2constants.h>
#include <float.h>
#include <math.h>

#define PATH_RAY_BIAS 1e-4f

int renderer3d_path_light_visible(
    const scene *s,
    vec3d origin,
    vec3d target
) {
    vec3d to_target = vec3d_sub(target, origin);

    const float distance_sq = vec3d_length_sq(to_target);

    if (distance_sq <= EPSILON * EPSILON) {
        return 0;
    }

    const float distance = sqrtf(distance_sq);
    const vec3d direction = vec3d_scale(to_target, 1.0f / distance);

    const ray3d shadow_ray = {
        .origin = origin,
        .direction = direction
    };

    hit_record shadow_record = {0};
    shadow_record.t = FLT_MAX;

    if (!scene_intersect_ray(s, shadow_ray, &shadow_record)) {
        return 0;
    }

    return fabsf(shadow_record.t - distance) <=
        (PATH_RAY_BIAS * 4.0f + distance * 1e-4f);
}

void renderer3d_path_nee_apply(
    const scene *s,
    vec3d hit_point,
    vec3d normal,
    path *p,
    vec3d light_point,
    vec3d light_normal,
    color emission,
    float area,
    const material *mat
) {
    vec3d to_light = vec3d_sub(light_point, hit_point);
    const float distance_sq = vec3d_length_sq(to_light);

    if (distance_sq <= EPSILON * EPSILON || area <= EPSILON) {
        return;
    }

    const float distance = sqrtf(distance_sq);
    const vec3d wi = vec3d_scale(to_light, 1.0f / distance);
    const float cos_theta = vec3d_dot(normal, wi);

    if (cos_theta <= 0.0f) {
        return;
    }

    const float cos_light = -vec3d_dot(light_normal, wi);
    if (cos_light <= 0.0f) {
        return;
    }

    if (!renderer3d_path_light_visible(s, hit_point, light_point)) {
        return;
    }

    const float pdf = distance_sq / (cos_light * area);
    if (pdf <= EPSILON) {
        return;
    }

    const float brdf = 1.0f / PI;
    const float weight = brdf * cos_theta / pdf;

    p->radiance.r += p->throughput.r * mat->albedo.r * emission.r * weight;
    p->radiance.g += p->throughput.g * mat->albedo.g * emission.g * weight;
    p->radiance.b += p->throughput.b * mat->albedo.b * emission.b * weight;
}
