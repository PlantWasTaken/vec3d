
#include <float.h>
#include <immintrin.h>
#include <math.h>
#include <string.h>

#include <renderer3d/path/bounce.h>
#include <renderer3d/material/scatter.h>
#include <renderer3d/random/random.h>
#include <renderer3d/scene/intersect.h>
#include <renderer3d/light/diffuse.h>
#include <renderer3d/shadow/directional.h>
#include <renderer3d/path/nee.h>
#include <renderer3d/sampling/blue_noise.h>

#include <ray3d/arithmetic.h>
#include <vec3d/arithmetic.h>
#include <vec3d/generate.h>
#include <vec3d/vector.h>

#include <rt2constants.h>

#define PATH_RAY_BIAS 1e-4f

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
        float weight = 1.0f;
        if (
            depth > 0U &&
            p->previous_delta == 0U &&
            p->previous_bsdf_pdf > 0.0f
        ) {
            const float environment_pdf = 1.0f / (2.0f * PI);
            weight = renderer3d_path_mis_weight(
                p->previous_bsdf_pdf,
                environment_pdf
            );
        }

        p->radiance.r += p->throughput.r * background.r * weight;
        p->radiance.g += p->throughput.g * background.g * weight;
        p->radiance.b += p->throughput.b * background.b * weight;

        p->active = 0;
        return;
    }

    if (record.mat.emission.r > 0.0f ||
        record.mat.emission.g > 0.0f ||
        record.mat.emission.b > 0.0f) {
        float weight = 1.0f;
        if (
            depth > 0U &&
            p->previous_delta == 0U &&
            p->previous_bsdf_pdf > 0.0f
        ) {
            const float light_pdf = renderer3d_path_light_pdf(
                s,
                &record,
                p->previous_point
            );
            if (light_pdf > 0.0f) {
                weight = renderer3d_path_mis_weight(
                    p->previous_bsdf_pdf,
                    light_pdf
                );
            }
        }

        if (vec3d_dot(p->ray.direction, record.normal) < 0.0f) {
            p->radiance.r += p->throughput.r * record.mat.emission.r * weight;
            p->radiance.g += p->throughput.g * record.mat.emission.g * weight;
            p->radiance.b += p->throughput.b * record.mat.emission.b * weight;
        }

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

    const int is_dielectric = material_is_dielectric(record.mat);

    /* Direct lighting (directional). */
    if (!is_dielectric) {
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

        /* Directly sample emissive geometry and the constant environment. */
        renderer3d_path_nee_all(s, &record, hit_point, normal, p, rng);
        renderer3d_path_nee_environment(
            s,
            hit_point,
            normal,
            p,
            rng,
            background,
            &record.mat
        );
    }

    vec3d random;
    if (p->sample_count > 0U) {
        random = renderer3d_blue_noise_sample3d(
            p->sample_index,
            p->sample_count,
            p->pixel_x,
            p->pixel_y,
            depth
        );
    } else {
        random = (vec3d){
            .x = renderer3d_rng_next_float(rng),
            .y = renderer3d_rng_next_float(rng),
            .z = is_dielectric ? renderer3d_rng_next_float(rng) : 0.0f
        };
    }

    color attenuation;

    /* Scatter needs the outward geometric normal so dielectric
     * entering/exiting detection works; it flips internally. */
    const vec3d direction = material_scatter(
        record.mat,
        p->ray.direction,
        vec3d_normalize(record.normal),
        random,
        &attenuation
    );

    p->throughput.r *= attenuation.r;
    p->throughput.g *= attenuation.g;
    p->throughput.b *= attenuation.b;

    p->previous_point = hit_point;
    p->previous_delta = is_dielectric ? 1U : 0U;
    p->previous_bsdf_pdf = is_dielectric
        ? 0.0f
        : fmaxf(vec3d_dot(direction, normal), 0.0f) / PI;

    const vec3d offset_normal =
        (vec3d_dot(direction, normal) > 0.0f) ? normal : vec3d_neg(normal);

    p->ray.origin = vec3d_add(
        record.point,
        vec3d_scale(offset_normal, PATH_RAY_BIAS)
    );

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

    if (depth == 0U) {
        for (int lane = 0; lane < 8; lane++) {
            p->primary_hit[lane] =
                p->active[lane] != 0U && records.hit[lane] != 0 ? 1U : 0U;
            if (p->primary_hit[lane] == 0U) {
                continue;
            }

            vec3d normal = {
                records.normal.x[lane],
                records.normal.y[lane],
                records.normal.z[lane]
            };
            const vec3d incident = {
                p->rays.direction.x[lane],
                p->rays.direction.y[lane],
                p->rays.direction.z[lane]
            };
            if (vec3d_dot(incident, normal) > 0.0f) {
                normal = vec3d_neg(normal);
            }
            normal = vec3d_normalize(normal);

            p->primary_normal.x[lane] = normal.x;
            p->primary_normal.y[lane] = normal.y;
            p->primary_normal.z[lane] = normal.z;
            p->primary_albedo.r[lane] = records.mat[lane].albedo.r;
            p->primary_albedo.g[lane] = records.mat[lane].albedo.g;
            p->primary_albedo.b[lane] = records.mat[lane].albedo.b;
            p->primary_depth[lane] = records.t[lane];
            p->primary_material_type[lane] =
                (uint32_t)records.mat[lane].type;
        }
    }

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

    vec3dx8_dot(&p->rays.direction, &records.normal, dot);

    float emission_weights[8];
    float environment_weights[8];
    float emissive_surfaces[8];
    for (int lane = 0; lane < 8; lane++) {
        const int has_emission =
            records.mat[lane].emission.r > 0.0f ||
            records.mat[lane].emission.g > 0.0f ||
            records.mat[lane].emission.b > 0.0f;
        const int front_facing = dot[lane] < 0.0f;
        emissive_surfaces[lane] =
            (hit[lane] != 0.0f && has_emission) ? 1.0f : 0.0f;
        emission_weights[lane] = 1.0f;
        environment_weights[lane] = 1.0f;

        if (
            hit[lane] != 0.0f &&
            has_emission &&
            front_facing &&
            depth > 0U &&
            p->previous_delta[lane] == 0U &&
            p->previous_bsdf_pdf[lane] > 0.0f
        ) {
            const hit_record light_record = {
                .hit = records.hit[lane],
                .object_type = records.object_type[lane],
                .object_index = records.object_index[lane],
                .t = records.t[lane],
                .point = {
                    records.point.x[lane],
                    records.point.y[lane],
                    records.point.z[lane]
                },
                .normal = {
                    records.normal.x[lane],
                    records.normal.y[lane],
                    records.normal.z[lane]
                },
                .mat = records.mat[lane]
            };
            const vec3d previous_point = {
                p->previous_point.x[lane],
                p->previous_point.y[lane],
                p->previous_point.z[lane]
            };
            const float light_pdf = renderer3d_path_light_pdf(
                s,
                &light_record,
                previous_point
            );
            if (light_pdf > 0.0f) {
                emission_weights[lane] = renderer3d_path_mis_weight(
                    p->previous_bsdf_pdf[lane],
                    light_pdf
                );
            }
        }

        if (
            depth > 0U &&
            p->previous_delta[lane] == 0U &&
            p->previous_bsdf_pdf[lane] > 0.0f
        ) {
            environment_weights[lane] = renderer3d_path_mis_weight(
                p->previous_bsdf_pdf[lane],
                1.0f / (2.0f * PI)
            );
        }
    }

    const __m256 emissive_surface_mask = _mm256_and_ps(
        hit_mask,
        _mm256_cmp_ps(
            _mm256_loadu_ps(emissive_surfaces),
            zero,
            _CMP_NEQ_OQ
        )
    );
    const __m256 emissive_mask = _mm256_and_ps(
        emissive_surface_mask,
        _mm256_cmp_ps(_mm256_loadu_ps(dot), zero, _CMP_LT_OQ)
    );
    const __m256 scatter_mask = _mm256_andnot_ps(
        emissive_surface_mask,
        hit_mask
    );
    const __m256 emission_weight = _mm256_loadu_ps(emission_weights);
    const __m256 environment_weight = _mm256_loadu_ps(environment_weights);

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
            _mm256_mul_ps(background_r, environment_weight)
        )
    );

    const __m256 background_radiance_g = _mm256_add_ps(
        radiance_g,
        _mm256_mul_ps(
            _mm256_loadu_ps(p->throughput.g),
            _mm256_mul_ps(background_g, environment_weight)
        )
    );

    const __m256 background_radiance_b = _mm256_add_ps(
        radiance_b,
        _mm256_mul_ps(
            _mm256_loadu_ps(p->throughput.b),
            _mm256_mul_ps(background_b, environment_weight)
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
            _mm256_mul_ps(emission_r, emission_weight)
        )
    );

    const __m256 emission_radiance_g = _mm256_add_ps(
        radiance_g,
        _mm256_mul_ps(
            _mm256_loadu_ps(p->throughput.g),
            _mm256_mul_ps(emission_g, emission_weight)
        )
    );

    const __m256 emission_radiance_b = _mm256_add_ps(
        radiance_b,
        _mm256_mul_ps(
            _mm256_loadu_ps(p->throughput.b),
            _mm256_mul_ps(emission_b, emission_weight)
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

    radiance_b = _mm256_blendv_ps(
        radiance_b,
        emission_radiance_b,
        emissive_mask
    );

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

    /* Outward geometric normal for material_scatter_x8 (dielectric
     * entering/exiting detection needs the unflipped normal).
     * Non-scatter lanes get a unit placeholder for safe normalize. */
    vec3dx8 geometric_normal;

    _mm256_storeu_ps(
        geometric_normal.x,
        _mm256_blendv_ps(
            zero,
            _mm256_loadu_ps(records.normal.x),
            scatter_mask
        )
    );

    _mm256_storeu_ps(
        geometric_normal.y,
        _mm256_blendv_ps(
            zero,
            _mm256_loadu_ps(records.normal.y),
            scatter_mask
        )
    );

    _mm256_storeu_ps(
        geometric_normal.z,
        _mm256_blendv_ps(
            one,
            _mm256_loadu_ps(records.normal.z),
            scatter_mask
        )
    );

    vec3dx8_normalize(&geometric_normal, &geometric_normal);

    const __m256 dielectric_mask = _mm256_cmp_ps(_mm256_setr_ps(
        records.mat[0].type == MATERIAL_DIELECTRIC ? 1.0f : 0.0f,
        records.mat[1].type == MATERIAL_DIELECTRIC ? 1.0f : 0.0f,
        records.mat[2].type == MATERIAL_DIELECTRIC ? 1.0f : 0.0f,
        records.mat[3].type == MATERIAL_DIELECTRIC ? 1.0f : 0.0f,
        records.mat[4].type == MATERIAL_DIELECTRIC ? 1.0f : 0.0f,
        records.mat[5].type == MATERIAL_DIELECTRIC ? 1.0f : 0.0f,
        records.mat[6].type == MATERIAL_DIELECTRIC ? 1.0f : 0.0f,
        records.mat[7].type == MATERIAL_DIELECTRIC ? 1.0f : 0.0f
    ), zero, _CMP_NEQ_OQ);
    const __m256 diffuse_scatter_mask = _mm256_andnot_ps(dielectric_mask, scatter_mask);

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
            diffuse_scatter_mask,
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

    /* Next Event Estimation: sample emissive shapes directly (per-lane dispatch). */
    for (int lane = 0; lane < 8; lane++) {
        if (active[lane] == 0.0f || hit[lane] == 0.0f) {
            continue;
        }

        if (records.mat[lane].emission.r > 0.0f ||
            records.mat[lane].emission.g > 0.0f ||
            records.mat[lane].emission.b > 0.0f) {
            continue;
        }

        if (records.mat[lane].type == MATERIAL_DIELECTRIC) {
            continue;
        }

        hit_record rec = {0};
        rec.hit = 1;
        rec.object_type = (scene_object_type)records.object_type[lane];
        rec.object_index = (size_t)records.object_index[lane];
        rec.t = records.t[lane];
        rec.point = (vec3d){
            records.point.x[lane] + normal.x[lane] * PATH_RAY_BIAS,
            records.point.y[lane] + normal.y[lane] * PATH_RAY_BIAS,
            records.point.z[lane] + normal.z[lane] * PATH_RAY_BIAS
        };
        rec.normal = (vec3d){normal.x[lane], normal.y[lane], normal.z[lane]};
        rec.mat = records.mat[lane];

        path lane_path = {0};
        lane_path.radiance = (color){p->radiance.r[lane], p->radiance.g[lane], p->radiance.b[lane]};
        lane_path.throughput = (color){p->throughput.r[lane], p->throughput.g[lane], p->throughput.b[lane]};
        lane_path.active = 1;

        renderer3d_rng lane_rng = { .state = rng->state[lane] };
        renderer3d_path_nee_all(s, &rec, rec.point, rec.normal, &lane_path, &lane_rng);
        renderer3d_path_nee_environment(
            s,
            rec.point,
            rec.normal,
            &lane_path,
            &lane_rng,
            background,
            &rec.mat
        );
        rng->state[lane] = lane_rng.state;

        p->radiance.r[lane] = lane_path.radiance.r;
        p->radiance.g[lane] = lane_path.radiance.g;
        p->radiance.b[lane] = lane_path.radiance.b;
    }

    /* reload radiance after scalar NEE lane updates */
    radiance_r = _mm256_loadu_ps(p->radiance.r);
    radiance_g = _mm256_loadu_ps(p->radiance.g);
    radiance_b = _mm256_loadu_ps(p->radiance.b);

    /* Blue-noise sample dimensions drive per-pixel BSDF choices. Legacy
     * callers without sample metadata continue to use the scalar RNG stream. */
    __m256i rng_state_before;
    memcpy(&rng_state_before, rng->state, sizeof(rng_state_before));

    vec3dx8 random;
    renderer3d_rng_next_float_x8(rng, random.x);
    renderer3d_rng_next_float_x8(rng, random.y);

    __m256i rng_state_after_xy;
    memcpy(&rng_state_after_xy, rng->state, sizeof(rng_state_after_xy));

    renderer3d_rng_next_float_x8(rng, random.z);

    __m256i rng_state_after_xyz;
    memcpy(&rng_state_after_xyz, rng->state, sizeof(rng_state_after_xyz));

    uint32_t sample_indices[8];
    uint32_t sample_counts[8];
    uint32_t pixel_x[8];
    uint32_t pixel_y[8];
    float blue_noise_enabled[8];
    for (int lane = 0; lane < 8; lane++) {
        sample_indices[lane] = p->sample_index[lane];
        sample_counts[lane] = p->sample_count[lane];
        pixel_x[lane] = p->pixel_x[lane];
        pixel_y[lane] = p->pixel_y[lane];
        blue_noise_enabled[lane] =
            p->sample_count[lane] > 0U ? 1.0f : 0.0f;
    }

    vec3dx8 blue_noise_random;
    renderer3d_blue_noise_sample3d_x8(
        sample_indices,
        sample_counts,
        pixel_x,
        pixel_y,
        depth,
        &blue_noise_random
    );

    const __m256 blue_noise_mask = _mm256_cmp_ps(
        _mm256_loadu_ps(blue_noise_enabled),
        zero,
        _CMP_NEQ_OQ
    );
    _mm256_storeu_ps(
        random.x,
        _mm256_blendv_ps(
            _mm256_loadu_ps(random.x),
            _mm256_loadu_ps(blue_noise_random.x),
            blue_noise_mask
        )
    );
    _mm256_storeu_ps(
        random.y,
        _mm256_blendv_ps(
            _mm256_loadu_ps(random.y),
            _mm256_loadu_ps(blue_noise_random.y),
            blue_noise_mask
        )
    );
    _mm256_storeu_ps(
        random.z,
        _mm256_blendv_ps(
            _mm256_loadu_ps(random.z),
            _mm256_loadu_ps(blue_noise_random.z),
            blue_noise_mask
        )
    );

    const __m256 legacy_scatter_mask = _mm256_andnot_ps(
        blue_noise_mask,
        scatter_mask
    );
    const __m256 legacy_dielectric_mask = _mm256_and_ps(
        dielectric_mask,
        legacy_scatter_mask
    );
    const __m256i legacy_scatter_bits = _mm256_castps_si256(
        legacy_scatter_mask
    );
    const __m256i legacy_dielectric_bits = _mm256_castps_si256(
        legacy_dielectric_mask
    );

    __m256i rng_state = _mm256_blendv_epi8(
        rng_state_before,
        rng_state_after_xy,
        legacy_scatter_bits
    );
    rng_state = _mm256_blendv_epi8(
        rng_state,
        rng_state_after_xyz,
        legacy_dielectric_bits
    );
    memcpy(rng->state, &rng_state, sizeof(rng_state));

    vec3dx8 directions;
    colorx8 attenuation;

    material_scatter_x8(
        records.mat,
        &p->rays.direction,
        &geometric_normal,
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
    float dir_dot_n[8];
    vec3dx8_dot(&directions, &normal, dir_dot_n);
    const __m256 sign_mask = _mm256_cmp_ps(_mm256_loadu_ps(dir_dot_n), zero, _CMP_GT_OQ);
    const __m256 signed_bias = _mm256_blendv_ps(_mm256_sub_ps(zero, bias), bias, sign_mask);

    _mm256_storeu_ps(
        origins.x,
        _mm256_add_ps(
            _mm256_loadu_ps(records.point.x),
            _mm256_mul_ps(_mm256_loadu_ps(normal.x), signed_bias)
        )
    );

    _mm256_storeu_ps(
        origins.y,
        _mm256_add_ps(
            _mm256_loadu_ps(records.point.y),
            _mm256_mul_ps(_mm256_loadu_ps(normal.y), signed_bias)
        )
    );

    _mm256_storeu_ps(
        origins.z,
        _mm256_add_ps(
            _mm256_loadu_ps(records.point.z),
            _mm256_mul_ps(_mm256_loadu_ps(normal.z), signed_bias)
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

    /* Record the sampled density needed to MIS-weight the next hit. */
    for (int lane = 0; lane < 8; lane++) {
        p->active[lane] = (
            p->active[lane] &&
            hit[lane] != 0.0f &&
            records.mat[lane].emission.r <= 0.0f &&
            records.mat[lane].emission.g <= 0.0f &&
            records.mat[lane].emission.b <= 0.0f
        ) ? 1U : 0U;

        if (p->active[lane] != 0U) {
            p->previous_point.x[lane] =
                records.point.x[lane] + normal.x[lane] * PATH_RAY_BIAS;
            p->previous_point.y[lane] =
                records.point.y[lane] + normal.y[lane] * PATH_RAY_BIAS;
            p->previous_point.z[lane] =
                records.point.z[lane] + normal.z[lane] * PATH_RAY_BIAS;

            if (records.mat[lane].type == MATERIAL_DIELECTRIC) {
                p->previous_bsdf_pdf[lane] = 0.0f;
                p->previous_delta[lane] = 1U;
            } else {
                const float cosine = dir_dot_n[lane] > 0.0f
                    ? dir_dot_n[lane]
                    : 0.0f;
                p->previous_bsdf_pdf[lane] = cosine / PI;
                p->previous_delta[lane] = 0U;
            }
        }
    }
}
