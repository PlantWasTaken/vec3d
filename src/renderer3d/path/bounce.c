
#include <float.h>
#include <immintrin.h>
#include <string.h>

#include <renderer3d/path/bounce.h>
#include <renderer3d/material/scatter.h>
#include <renderer3d/random/random.h>
#include <renderer3d/scene/intersect.h>
#include <renderer3d/light/diffuse.h>
#include <renderer3d/shadow/directional.h>

#include <ray3d/arithmetic.h>
#include <vec3d/arithmetic.h>
#include <vec3d/generate.h>
#include <vec3d/vector.h>

#include <rt2constants.h>

#define PATH_RAY_BIAS 1e-4f

static int renderer3d_path_light_visible(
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

void renderer3d_path_bounce(
    const scene *s,
    path *p,
    renderer3d_rng *rng,
    color background,
    uint32_t depth
) {
    if (!p->active) {
        return;
    }

    hit_record record = {0};
    record.t = FLT_MAX;

    if (!scene_intersect_ray(s, p->ray, &record)) {
        p->radiance.r += p->throughput.r * background.r;
        p->radiance.g += p->throughput.g * background.g;
        p->radiance.b += p->throughput.b * background.b;

        p->active = 0;
        return;
    }

    /* Add hit emission only on primary rays to avoid double-counting
     * when direct light sampling (NEE) is enabled. */
    if (depth == 0U) {
        p->radiance.r += p->throughput.r * record.mat.emission.r;
        p->radiance.g += p->throughput.g * record.mat.emission.g;
        p->radiance.b += p->throughput.b * record.mat.emission.b;
    }

    if (record.mat.emission.r > 0.0f ||
        record.mat.emission.g > 0.0f ||
        record.mat.emission.b > 0.0f) {
        p->active = 0;
        return;
    }

    vec3d normal = record.normal;

    if (vec3d_dot(p->ray.direction, normal) > 0.0f) {
        normal = vec3d_neg(normal);
    }

    normal = vec3d_normalize(normal);

    const vec3d hit_point = vec3d_add(
        record.point,
        vec3d_scale(normal, PATH_RAY_BIAS)
    );

    /* Direct lighting (directional). */
    for (size_t i = 0; i < s->directional_light_count; i++) {
        const directional_light light = s->directional_lights[i];

        const color direct = light_diffuse(
            record.mat,
            light,
            normal
        );

        if (direct.r <= 0.0f &&
            direct.g <= 0.0f &&
            direct.b <= 0.0f) {
            continue;
        }

        if (shadow_directional(s, &record, light)) {
            continue;
        }

        p->radiance.r += p->throughput.r * direct.r;
        p->radiance.g += p->throughput.g * direct.g;
        p->radiance.b += p->throughput.b * direct.b;
    }

    /* Next Event Estimation: sample emissive spheres directly. */
    for (size_t i = 0; i < s->sphere_count; i++) {
        const scene_sphere *light = &s->spheres[i];
        const color emission = light->material.emission;

        if (emission.r <= 0.0f &&
            emission.g <= 0.0f &&
            emission.b <= 0.0f) {
            continue;
        }

        if (record.object_type == SCENE_OBJECT_SPHERE &&
            record.object_index == i) {
            continue;
        }

        const vec3d random_light = {
            .x = renderer3d_rng_next_float(rng),
            .y = renderer3d_rng_next_float(rng),
            .z = renderer3d_rng_next_float(rng)
        };

        const vec3d light_point = vec3d_random_in_sphere_surface_at(
            light->geometry.center,
            light->geometry.radius,
            random_light
        );

        vec3d to_light = vec3d_sub(light_point, hit_point);
        const float distance_sq = vec3d_length_sq(to_light);

        if (distance_sq <= EPSILON * EPSILON) {
            continue;
        }

        const float distance = sqrtf(distance_sq);
        const vec3d wi = vec3d_scale(to_light, 1.0f / distance);

        const float cos_theta = vec3d_dot(normal, wi);

        if (cos_theta <= 0.0f) {
            continue;
        }

        const vec3d light_normal = vec3d_normalize(vec3d_sub(
            light_point,
            light->geometry.center
        ));

        float cos_light = -vec3d_dot(light_normal, wi);

        if (cos_light <= 0.0f) {
            continue;
        }

        if (!renderer3d_path_light_visible(s, hit_point, light_point)) {
            continue;
        }

        const float area =
            4.0f * PI * light->geometry.radius * light->geometry.radius;
        const float pdf = distance_sq / (cos_light * area);
        const float brdf = 1.0f / PI;
        const float weight = brdf * cos_theta / pdf;

        p->radiance.r += p->throughput.r * record.mat.albedo.r * emission.r * weight;
        p->radiance.g += p->throughput.g * record.mat.albedo.g * emission.g * weight;
        p->radiance.b += p->throughput.b * record.mat.albedo.b * emission.b * weight;
    }

    const vec3d random = {
        .x = renderer3d_rng_next_float(rng),
        .y = renderer3d_rng_next_float(rng),
        .z = 0.0f
    };

    color attenuation;

    const vec3d direction = material_scatter_diffuse(
        record.mat,
        normal,
        random,
        &attenuation
    );

    p->throughput.r *= attenuation.r;
    p->throughput.g *= attenuation.g;
    p->throughput.b *= attenuation.b;

    p->ray.origin = hit_point;

    p->ray.direction = direction;
}

void renderer3d_path_bounce_x8(
    const scene *s,
    pathx8 *p,
    renderer3d_rngx8 *rng,
    color background,
    uint32_t depth
) {
    hit_recordx8 records;
    scene_intersect_ray_x8(s, &p->rays, &records);

    float active[8];
    float hit[8];
    float dot[8];

    for (int lane = 0; lane < 8; lane++) {
        active[lane] = p->active[lane] ? 1.0f : 0.0f;
        hit[lane] = (p->active[lane] && records.hit[lane])
            ? 1.0f
            : 0.0f;
    }

    const __m256 zero = _mm256_setzero_ps();
    const __m256 one = _mm256_set1_ps(1.0f);
    const __m256 bias = _mm256_set1_ps(PATH_RAY_BIAS);

    const __m256 active_mask = _mm256_cmp_ps(
        _mm256_loadu_ps(active),
        zero,
        _CMP_NEQ_OQ
    );

    const __m256 hit_mask = _mm256_cmp_ps(
        _mm256_loadu_ps(hit),
        zero,
        _CMP_NEQ_OQ
    );

    const __m256 miss_mask = _mm256_andnot_ps(
        hit_mask,
        active_mask
    );

    const __m256 emission_r = _mm256_setr_ps(
        records.mat[0].emission.r,
        records.mat[1].emission.r,
        records.mat[2].emission.r,
        records.mat[3].emission.r,
        records.mat[4].emission.r,
        records.mat[5].emission.r,
        records.mat[6].emission.r,
        records.mat[7].emission.r
    );

    const __m256 emission_g = _mm256_setr_ps(
        records.mat[0].emission.g,
        records.mat[1].emission.g,
        records.mat[2].emission.g,
        records.mat[3].emission.g,
        records.mat[4].emission.g,
        records.mat[5].emission.g,
        records.mat[6].emission.g,
        records.mat[7].emission.g
    );

    const __m256 emission_b = _mm256_setr_ps(
        records.mat[0].emission.b,
        records.mat[1].emission.b,
        records.mat[2].emission.b,
        records.mat[3].emission.b,
        records.mat[4].emission.b,
        records.mat[5].emission.b,
        records.mat[6].emission.b,
        records.mat[7].emission.b
    );

    const __m256 emissive_mask = _mm256_and_ps(
        hit_mask,
        _mm256_or_ps(
            _mm256_cmp_ps(emission_r, zero, _CMP_GT_OQ),
            _mm256_or_ps(
                _mm256_cmp_ps(emission_g, zero, _CMP_GT_OQ),
                _mm256_cmp_ps(emission_b, zero, _CMP_GT_OQ)
            )
        )
    );

    const __m256 scatter_mask = _mm256_andnot_ps(
        emissive_mask,
        hit_mask
    );

    const __m256 background_r = _mm256_set1_ps(background.r);
    const __m256 background_g = _mm256_set1_ps(background.g);
    const __m256 background_b = _mm256_set1_ps(background.b);

    __m256 radiance_r = _mm256_loadu_ps(p->radiance.r);
    __m256 radiance_g = _mm256_loadu_ps(p->radiance.g);
    __m256 radiance_b = _mm256_loadu_ps(p->radiance.b);

    const __m256 background_radiance_r = _mm256_add_ps(
        radiance_r,
        _mm256_mul_ps(
            _mm256_loadu_ps(p->throughput.r),
            background_r
        )
    );

    const __m256 background_radiance_g = _mm256_add_ps(
        radiance_g,
        _mm256_mul_ps(
            _mm256_loadu_ps(p->throughput.g),
            background_g
        )
    );

    const __m256 background_radiance_b = _mm256_add_ps(
        radiance_b,
        _mm256_mul_ps(
            _mm256_loadu_ps(p->throughput.b),
            background_b
        )
    );

    radiance_r = _mm256_blendv_ps(
        radiance_r,
        background_radiance_r,
        miss_mask
    );

    radiance_g = _mm256_blendv_ps(
        radiance_g,
        background_radiance_g,
        miss_mask
    );

    radiance_b = _mm256_blendv_ps(
        radiance_b,
        background_radiance_b,
        miss_mask
    );

    const __m256 emission_radiance_r = _mm256_add_ps(
        radiance_r,
        _mm256_mul_ps(
            _mm256_loadu_ps(p->throughput.r),
            emission_r
        )
    );

    const __m256 emission_radiance_g = _mm256_add_ps(
        radiance_g,
        _mm256_mul_ps(
            _mm256_loadu_ps(p->throughput.g),
            emission_g
        )
    );

    const __m256 emission_radiance_b = _mm256_add_ps(
        radiance_b,
        _mm256_mul_ps(
            _mm256_loadu_ps(p->throughput.b),
            emission_b
        )
    );

    radiance_r = _mm256_blendv_ps(
        radiance_r,
        emission_radiance_r,
        emissive_mask
    );

    radiance_g = _mm256_blendv_ps(
        radiance_g,
        emission_radiance_g,
        emissive_mask
    );

    /* Add hit emission only on primary rays to avoid double-counting
     * when direct light sampling (NEE) is enabled. */
    if (depth == 0U) {
        radiance_r = _mm256_blendv_ps(
            radiance_r,
            emission_radiance_r,
            hit_mask
        );

        radiance_g = _mm256_blendv_ps(
            radiance_g,
            emission_radiance_g,
            hit_mask
        );

        radiance_b = _mm256_blendv_ps(
            radiance_b,
            emission_radiance_b,
            hit_mask
        );
    }

    vec3dx8_dot(&p->rays.direction, &records.normal, dot);

    const __m256 flip_mask = _mm256_cmp_ps(
        _mm256_loadu_ps(dot),
        zero,
        _CMP_GT_OQ
    );

    vec3dx8 normal;

    _mm256_storeu_ps(
        normal.x,
        _mm256_blendv_ps(
            _mm256_loadu_ps(records.normal.x),
            _mm256_sub_ps(zero, _mm256_loadu_ps(records.normal.x)),
            flip_mask
        )
    );

    _mm256_storeu_ps(
        normal.y,
        _mm256_blendv_ps(
            _mm256_loadu_ps(records.normal.y),
            _mm256_sub_ps(zero, _mm256_loadu_ps(records.normal.y)),
            flip_mask
        )
    );

    _mm256_storeu_ps(
        normal.z,
        _mm256_blendv_ps(
            _mm256_loadu_ps(records.normal.z),
            _mm256_sub_ps(zero, _mm256_loadu_ps(records.normal.z)),
            flip_mask
        )
    );

    _mm256_storeu_ps(
        normal.x,
        _mm256_blendv_ps(zero, _mm256_loadu_ps(normal.x), scatter_mask)
    );

    _mm256_storeu_ps(
        normal.y,
        _mm256_blendv_ps(zero, _mm256_loadu_ps(normal.y), scatter_mask)
    );

    _mm256_storeu_ps(
        normal.z,
        _mm256_blendv_ps(one, _mm256_loadu_ps(normal.z), scatter_mask)
    );

    vec3dx8_normalize(&normal, &normal);

    /* Direct directional lighting. */
    for (size_t i = 0; i < s->directional_light_count; i++) {
        const directional_light source = s->directional_lights[i];

        directional_lightx8 light;

        _mm256_storeu_ps(
            light.direction.x,
            _mm256_set1_ps(source.direction.x)
        );

        _mm256_storeu_ps(
            light.direction.y,
            _mm256_set1_ps(source.direction.y)
        );

        _mm256_storeu_ps(
            light.direction.z,
            _mm256_set1_ps(source.direction.z)
        );

        _mm256_storeu_ps(
            light.c.r,
            _mm256_set1_ps(source.c.r)
        );

        _mm256_storeu_ps(
            light.c.g,
            _mm256_set1_ps(source.c.g)
        );

        _mm256_storeu_ps(
            light.c.b,
            _mm256_set1_ps(source.c.b)
        );

        int shadowed[8];

        shadow_directional_x8(
            s,
            &records,
            &light,
            shadowed
        );

        colorx8 direct;

        light_diffuse_x8(
            records.mat,
            &light,
            &normal,
            &direct
        );

        float visible[8];

        for (int lane = 0; lane < 8; lane++) {
            visible[lane] = (
                p->active[lane] &&
                records.hit[lane] &&
                !shadowed[lane]
            ) ? 1.0f : 0.0f;
        }

        const __m256 visible_mask = _mm256_and_ps(
            scatter_mask,
            _mm256_cmp_ps(
                _mm256_loadu_ps(visible),
                zero,
                _CMP_NEQ_OQ
            )
        );

        const __m256 direct_radiance_r = _mm256_add_ps(
            radiance_r,
            _mm256_mul_ps(
                _mm256_loadu_ps(p->throughput.r),
                _mm256_loadu_ps(direct.r)
            )
        );

        const __m256 direct_radiance_g = _mm256_add_ps(
            radiance_g,
            _mm256_mul_ps(
                _mm256_loadu_ps(p->throughput.g),
                _mm256_loadu_ps(direct.g)
            )
        );

        const __m256 direct_radiance_b = _mm256_add_ps(
            radiance_b,
            _mm256_mul_ps(
                _mm256_loadu_ps(p->throughput.b),
                _mm256_loadu_ps(direct.b)
            )
        );

        radiance_r = _mm256_blendv_ps(
            radiance_r,
            direct_radiance_r,
            visible_mask
        );

        radiance_g = _mm256_blendv_ps(
            radiance_g,
            direct_radiance_g,
            visible_mask
        );

        radiance_b = _mm256_blendv_ps(
            radiance_b,
            direct_radiance_b,
            visible_mask
        );
    }

    _mm256_storeu_ps(p->radiance.r, radiance_r);
    _mm256_storeu_ps(p->radiance.g, radiance_g);
    _mm256_storeu_ps(p->radiance.b, radiance_b);

    /* Next Event Estimation (scalar lane loop for now, keeps x8 state/masks). */
    for (size_t i = 0; i < s->sphere_count; i++) {
        const scene_sphere *light = &s->spheres[i];
        const color emission = light->material.emission;

        if (emission.r <= 0.0f &&
            emission.g <= 0.0f &&
            emission.b <= 0.0f) {
            continue;
        }

        for (int lane = 0; lane < 8; lane++) {
            if (!p->active[lane] || !records.hit[lane]) {
                continue;
            }

            if (records.mat[lane].emission.r > 0.0f ||
                records.mat[lane].emission.g > 0.0f ||
                records.mat[lane].emission.b > 0.0f) {
                continue;
            }

            if (records.object_type[lane] == SCENE_OBJECT_SPHERE &&
                records.object_index[lane] == i) {
                continue;
            }

            const vec3d hit_point = {
                .x = records.point.x[lane] + normal.x[lane] * PATH_RAY_BIAS,
                .y = records.point.y[lane] + normal.y[lane] * PATH_RAY_BIAS,
                .z = records.point.z[lane] + normal.z[lane] * PATH_RAY_BIAS
            };

            const vec3d random_light = {
                .x = renderer3d_rng_next_float_x8_lane(rng, lane),
                .y = renderer3d_rng_next_float_x8_lane(rng, lane),
                .z = renderer3d_rng_next_float_x8_lane(rng, lane)
            };

            const vec3d light_point = vec3d_random_in_sphere_surface_at(
                light->geometry.center,
                light->geometry.radius,
                random_light
            );

            vec3d to_light = vec3d_sub(light_point, hit_point);
            const float distance_sq = vec3d_length_sq(to_light);

            if (distance_sq <= EPSILON * EPSILON) {
                continue;
            }

            const float distance = sqrtf(distance_sq);
            const vec3d wi = vec3d_scale(to_light, 1.0f / distance);
            const vec3d n = {normal.x[lane], normal.y[lane], normal.z[lane]};
            const float cos_theta = vec3d_dot(n, wi);

            if (cos_theta <= 0.0f) {
                continue;
            }

            const vec3d light_normal = vec3d_normalize(vec3d_sub(
                light_point,
                light->geometry.center
            ));
            const float cos_light = -vec3d_dot(light_normal, wi);

            if (cos_light <= 0.0f) {
                continue;
            }

            if (!renderer3d_path_light_visible(s, hit_point, light_point)) {
                continue;
            }

            const float area =
                4.0f * PI * light->geometry.radius * light->geometry.radius;
            const float pdf = distance_sq / (cos_light * area);
            const float brdf = 1.0f / PI;
            const float weight = brdf * cos_theta / pdf;

            p->radiance.r[lane] += p->throughput.r[lane] * records.mat[lane].albedo.r * emission.r * weight;
            p->radiance.g[lane] += p->throughput.g[lane] * records.mat[lane].albedo.g * emission.g * weight;
            p->radiance.b[lane] += p->throughput.b[lane] * records.mat[lane].albedo.b * emission.b * weight;
        }
    }

    /* reload radiance after scalar NEE lane updates */
    radiance_r = _mm256_loadu_ps(p->radiance.r);
    radiance_g = _mm256_loadu_ps(p->radiance.g);
    radiance_b = _mm256_loadu_ps(p->radiance.b);

    // Advance RNG only for paths that will scatter.
    __m256i rng_state_before;
    memcpy(&rng_state_before, rng->state, sizeof(rng_state_before));

    vec3dx8 random;

    renderer3d_rng_next_float_x8(rng, random.x);
    renderer3d_rng_next_float_x8(rng, random.y);

    _mm256_storeu_ps(random.z, zero);

    __m256i rng_state_after;
    memcpy(&rng_state_after, rng->state, sizeof(rng_state_after));

    const __m256i rng_mask = _mm256_castps_si256(scatter_mask);

    const __m256i rng_state = _mm256_blendv_epi8(
        rng_state_before,
        rng_state_after,
        rng_mask
    );

    memcpy(rng->state, &rng_state, sizeof(rng_state));

    vec3dx8 directions;
    colorx8 attenuation;

    material_scatter_diffuse_x8(
        records.mat,
        &normal,
        &random,
        &directions,
        &attenuation
    );

    const __m256 throughput_r = _mm256_mul_ps(
        _mm256_loadu_ps(p->throughput.r),
        _mm256_loadu_ps(attenuation.r)
    );

    const __m256 throughput_g = _mm256_mul_ps(
        _mm256_loadu_ps(p->throughput.g),
        _mm256_loadu_ps(attenuation.g)
    );

    const __m256 throughput_b = _mm256_mul_ps(
        _mm256_loadu_ps(p->throughput.b),
        _mm256_loadu_ps(attenuation.b)
    );

    _mm256_storeu_ps(
        p->throughput.r,
        _mm256_blendv_ps(
            _mm256_loadu_ps(p->throughput.r),
            throughput_r,
            scatter_mask
        )
    );

    _mm256_storeu_ps(
        p->throughput.g,
        _mm256_blendv_ps(
            _mm256_loadu_ps(p->throughput.g),
            throughput_g,
            scatter_mask
        )
    );

    _mm256_storeu_ps(
        p->throughput.b,
        _mm256_blendv_ps(
            _mm256_loadu_ps(p->throughput.b),
            throughput_b,
            scatter_mask
        )
    );

    vec3dx8 origins;

    _mm256_storeu_ps(
        origins.x,
        _mm256_add_ps(
            _mm256_loadu_ps(records.point.x),
            _mm256_mul_ps(_mm256_loadu_ps(normal.x), bias)
        )
    );

    _mm256_storeu_ps(
        origins.y,
        _mm256_add_ps(
            _mm256_loadu_ps(records.point.y),
            _mm256_mul_ps(_mm256_loadu_ps(normal.y), bias)
        )
    );

    _mm256_storeu_ps(
        origins.z,
        _mm256_add_ps(
            _mm256_loadu_ps(records.point.z),
            _mm256_mul_ps(_mm256_loadu_ps(normal.z), bias)
        )
    );

    _mm256_storeu_ps(
        p->rays.origin.x,
        _mm256_blendv_ps(
            _mm256_loadu_ps(p->rays.origin.x),
            _mm256_loadu_ps(origins.x),
            scatter_mask
        )
    );

    _mm256_storeu_ps(
        p->rays.origin.y,
        _mm256_blendv_ps(
            _mm256_loadu_ps(p->rays.origin.y),
            _mm256_loadu_ps(origins.y),
            scatter_mask
        )
    );

    _mm256_storeu_ps(
        p->rays.origin.z,
        _mm256_blendv_ps(
            _mm256_loadu_ps(p->rays.origin.z),
            _mm256_loadu_ps(origins.z),
            scatter_mask
        )
    );

    _mm256_storeu_ps(
        p->rays.direction.x,
        _mm256_blendv_ps(
            _mm256_loadu_ps(p->rays.direction.x),
            _mm256_loadu_ps(directions.x),
            scatter_mask
        )
    );

    _mm256_storeu_ps(
        p->rays.direction.y,
        _mm256_blendv_ps(
            _mm256_loadu_ps(p->rays.direction.y),
            _mm256_loadu_ps(directions.y),
            scatter_mask
        )
    );

    _mm256_storeu_ps(
        p->rays.direction.z,
        _mm256_blendv_ps(
            _mm256_loadu_ps(p->rays.direction.z),
            _mm256_loadu_ps(directions.z),
            scatter_mask
        )
    );

    // A path remains active only when it scattered.
    for (int lane = 0; lane < 8; lane++) {
        p->active[lane] = (
            p->active[lane] &&
            hit[lane] != 0.0f &&
            records.mat[lane].emission.r <= 0.0f &&
            records.mat[lane].emission.g <= 0.0f &&
            records.mat[lane].emission.b <= 0.0f
        ) ? 1U : 0U;
    }
}
