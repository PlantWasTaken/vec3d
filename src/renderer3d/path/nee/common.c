#include "nee_internal.h"
#include <renderer3d/scene/intersect.h>
#include <renderer3d/random/random.h>
#include <ray3d/arithmetic.h>
#include <vec3d/generate.h>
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

    if (distance_sq <= EPSILON * EPSILON || area <= 0.0f) {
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
    if (pdf <= 0.0f || !isfinite(pdf)) {
        return;
    }

    const float brdf = 1.0f / PI;
    const float bsdf_pdf = cos_theta * brdf;
    const float mis_weight = renderer3d_path_mis_weight(pdf, bsdf_pdf);
    const float weight = brdf * cos_theta / pdf * mis_weight;

    p->radiance.r += p->throughput.r * mat->albedo.r * emission.r * weight;
    p->radiance.g += p->throughput.g * mat->albedo.g * emission.g * weight;
    p->radiance.b += p->throughput.b * mat->albedo.b * emission.b * weight;
}

float renderer3d_path_mis_weight(float sampled_pdf, float other_pdf)
{
    if (sampled_pdf <= 0.0f) {
        return 0.0f;
    }
    if (other_pdf <= 0.0f) {
        return 1.0f;
    }

    if (sampled_pdf >= other_pdf) {
        const float ratio = other_pdf / sampled_pdf;
        return 1.0f / (1.0f + ratio * ratio);
    }

    const float ratio = sampled_pdf / other_pdf;
    const float ratio_sq = ratio * ratio;
    return ratio_sq / (1.0f + ratio_sq);
}

void renderer3d_path_nee_environment(
    const scene *s,
    vec3d hit_point,
    vec3d normal,
    path *p,
    renderer3d_rng *rng,
    color environment,
    const material *mat
)
{
    if (
        s == NULL || p == NULL || rng == NULL || mat == NULL ||
        (environment.r <= 0.0f &&
         environment.g <= 0.0f &&
         environment.b <= 0.0f)
    ) {
        return;
    }

    const vec3d random = {
        .x = renderer3d_rng_next_float(rng),
        .y = renderer3d_rng_next_float(rng),
        .z = 0.0f
    };
    const vec3d direction = vec3d_random_in_hemisphere(normal, random);
    const float cos_surface = vec3d_dot(normal, direction);
    if (cos_surface <= 0.0f) {
        return;
    }

    const ray3d shadow_ray = {
        .origin = hit_point,
        .direction = direction
    };
    hit_record shadow_record = {0};
    shadow_record.t = FLT_MAX;
    if (scene_intersect_ray(s, shadow_ray, &shadow_record)) {
        return;
    }

    const float environment_pdf = 1.0f / (2.0f * PI);
    const float bsdf_pdf = cos_surface / PI;
    const float mis_weight =
        renderer3d_path_mis_weight(environment_pdf, bsdf_pdf);
    const float scale =
        (cos_surface / PI) / environment_pdf * mis_weight;

    p->radiance.r += p->throughput.r * mat->albedo.r * environment.r * scale;
    p->radiance.g += p->throughput.g * mat->albedo.g * environment.g * scale;
    p->radiance.b += p->throughput.b * mat->albedo.b * environment.b * scale;
}
