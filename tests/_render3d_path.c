#include <stdio.h>
#include <stdint.h>
#include <assert.h>
#include <math.h>

#include <renderer3d/path/bounce.h>
#include <renderer3d/random/random.h>
#include <renderer3d/path/trace.h>
#include <renderer3d/path/nee.h>
#include <renderer3d/material/scatter.h>
#include <renderer3d/sampling/blue_noise.h>

#include <vec3d/vector.h>
#include <rt2constants.h>

void test_renderer3d_path(void);

static void assert_float_near(float actual, float expected, float tolerance) {
    assert(fabsf(actual - expected) <= tolerance);
}

static void test_renderer3d_path_scalar_hit(void) {
    puts("Testing renderer3d_path_scalar_hit");

    scene_sphere sphere = {
        .geometry = {
            .center = {0.0f, 0.0f, -3.0f},
            .radius = 1.0f
        },
        .material = {
            .albedo = {0.8f, 0.4f, 0.2f}
        }
    };

    const scene s = {
        .spheres = &sphere,
        .sphere_count = 1
    };

    const color background = {0.1f, 0.2f, 0.3f};

    path p = {
        .ray = {
            .origin = {0.0f, 0.0f, 0.0f},
            .direction = {0.0f, 0.0f, -1.0f}
        },
        .throughput = {1.0f, 1.0f, 1.0f},
        .radiance = {0.0f, 0.0f, 0.0f},
        .active = 1
    };

    renderer3d_rng rng;
    renderer3d_rng_seed(&rng, 123U);

    renderer3d_path_bounce(&s, &p, &rng, background, 0U);

    assert(p.active == 1);

    assert_float_near(p.throughput.r, 0.8f, 1e-6f);
    assert_float_near(p.throughput.g, 0.4f, 1e-6f);
    assert_float_near(p.throughput.b, 0.2f, 1e-6f);

    assert_float_near(p.ray.origin.z, -1.9999f, 1e-5f);

    assert_float_near(vec3d_length(p.ray.direction), 1.0f, 1e-5f);
    assert(p.ray.direction.z > 0.0f);

    /* The constant environment is explicitly sampled at this diffuse hit. */
    assert(p.radiance.r > 0.0f);
    assert(p.radiance.g > 0.0f);
    assert(p.radiance.b > 0.0f);
}

static void test_renderer3d_path_scalar_miss(void) {
    puts("Testing renderer3d_path_scalar_miss");

    const scene s = {0};

    const color background = {0.2f, 0.4f, 0.6f};

    path p = {
        .ray = {
            .origin = {1.0f, 2.0f, 3.0f},
            .direction = {0.0f, 0.0f, -1.0f}
        },
        .throughput = {0.5f, 0.25f, 0.75f},
        .radiance = {0.1f, 0.2f, 0.3f},
        .active = 1
    };

    const ray3d original_ray = p.ray;

    renderer3d_rng rng;
    renderer3d_rng_seed(&rng, 123U);

    renderer3d_path_bounce(&s, &p, &rng, background, 0U);

    assert(p.active == 0);

    assert_float_near(p.throughput.r, 0.5f, 1e-6f);
    assert_float_near(p.throughput.g, 0.25f, 1e-6f);
    assert_float_near(p.throughput.b, 0.75f, 1e-6f);

    assert_float_near(p.ray.origin.x, original_ray.origin.x, 1e-6f);
    assert_float_near(p.ray.origin.y, original_ray.origin.y, 1e-6f);
    assert_float_near(p.ray.origin.z, original_ray.origin.z, 1e-6f);

    assert_float_near(p.radiance.r, 0.2f, 1e-6f);
    assert_float_near(p.radiance.g, 0.3f, 1e-6f);
    assert_float_near(p.radiance.b, 0.75f, 1e-6f);

    // A miss must not consume random numbers.
    assert(rng.state == 123U);
}

static void test_blue_noise_material_bounces_scalar_and_x8(void) {
    puts("Testing blue-noise material bounces scalar/x8");
    scene_sphere sphere = {
        .geometry = {
            .center = {0.0f, 0.0f, -3.0f},
            .radius = 1.0f
        },
        .material = {
            .albedo = {0.7f, 0.5f, 0.3f},
            .emission = {0.0f, 0.0f, 0.0f},
            .type = MATERIAL_DIFFUSE,
            .ior = 1.0f
        }
    };
    const scene s = {.spheres = &sphere, .sphere_count = 1U};

    path scalar = {
        .ray = {
            .origin = {0.0f, 0.0f, 0.0f},
            .direction = {0.0f, 0.0f, -1.0f}
        },
        .throughput = {1.0f, 1.0f, 1.0f},
        .sample_index = 7U,
        .sample_count = 16U,
        .pixel_x = 11U,
        .pixel_y = 19U,
        .active = 1U
    };
    const vec3d scalar_random = renderer3d_blue_noise_sample3d(
        scalar.sample_index,
        scalar.sample_count,
        scalar.pixel_x,
        scalar.pixel_y,
        0U
    );
    color scalar_attenuation;
    const vec3d scalar_expected = material_scatter(
        sphere.material,
        scalar.ray.direction,
        (vec3d){0.0f, 0.0f, 1.0f},
        scalar_random,
        &scalar_attenuation
    );
    renderer3d_rng scalar_rng;
    renderer3d_rng_seed(&scalar_rng, 77U);
    renderer3d_path_bounce(&s, &scalar, &scalar_rng, (color){0}, 0U);
    assert_float_near(scalar.ray.direction.x, scalar_expected.x, 1e-6f);
    assert_float_near(scalar.ray.direction.y, scalar_expected.y, 1e-6f);
    assert_float_near(scalar.ray.direction.z, scalar_expected.z, 1e-6f);
    assert(scalar_rng.state == 77U);

    pathx8 lanes = {0};
    uint32_t seeds[8];
    for (int lane = 0; lane < 8; lane++) {
        lanes.rays.direction.z[lane] = -1.0f;
        lanes.throughput.r[lane] = 1.0f;
        lanes.throughput.g[lane] = 1.0f;
        lanes.throughput.b[lane] = 1.0f;
        lanes.sample_index[lane] = (uint32_t)lane;
        lanes.sample_count[lane] = 16U;
        lanes.pixel_x[lane] = (uint32_t)(10 + lane);
        lanes.pixel_y[lane] = (uint32_t)(20 + lane * 3);
        lanes.active[lane] = 1U;
        seeds[lane] = 100U + (uint32_t)lane;
    }

    renderer3d_rngx8 lane_rng;
    renderer3d_rng_seed_x8(&lane_rng, seeds);
    renderer3d_path_bounce_x8(&s, &lanes, &lane_rng, (color){0}, 0U);

    for (int lane = 0; lane < 8; lane++) {
        const vec3d random = renderer3d_blue_noise_sample3d(
            lanes.sample_index[lane],
            lanes.sample_count[lane],
            lanes.pixel_x[lane],
            lanes.pixel_y[lane],
            0U
        );
        color attenuation;
        const vec3d expected = material_scatter(
            sphere.material,
            (vec3d){0.0f, 0.0f, -1.0f},
            (vec3d){0.0f, 0.0f, 1.0f},
            random,
            &attenuation
        );
        assert_float_near(lanes.rays.direction.x[lane], expected.x, 1e-6f);
        assert_float_near(lanes.rays.direction.y[lane], expected.y, 1e-6f);
        assert_float_near(lanes.rays.direction.z[lane], expected.z, 1e-6f);
        assert(lane_rng.state[lane] == seeds[lane]);
    }
}

static void test_environment_mis_weight_scalar_and_x8(void) {
    puts("Testing environment MIS scalar/x8");
    const scene s = {0};
    const color environment = {0.6f, 0.4f, 0.2f};
    const float expected_weight = renderer3d_path_mis_weight(
        0.5f,
        1.0f / (2.0f * PI)
    );

    path scalar = {
        .ray = {
            .origin = {0.0f, 0.0f, 0.0f},
            .direction = {0.0f, 0.0f, -1.0f}
        },
        .throughput = {1.0f, 1.0f, 1.0f},
        .previous_bsdf_pdf = 0.5f,
        .previous_delta = 0U,
        .active = 1U
    };
    renderer3d_rng scalar_rng;
    renderer3d_rng_seed(&scalar_rng, 1U);
    renderer3d_path_bounce(&s, &scalar, &scalar_rng, environment, 1U);
    assert_float_near(scalar.radiance.r, environment.r * expected_weight, 1e-6f);
    assert_float_near(scalar.radiance.g, environment.g * expected_weight, 1e-6f);
    assert_float_near(scalar.radiance.b, environment.b * expected_weight, 1e-6f);

    pathx8 lanes = {0};
    const uint32_t seeds[8] = {1U,2U,3U,4U,5U,6U,7U,8U};
    renderer3d_rngx8 lane_rng;
    renderer3d_rng_seed_x8(&lane_rng, seeds);
    for (int lane = 0; lane < 8; lane++) {
        lanes.rays.direction.z[lane] = -1.0f;
        lanes.throughput.r[lane] = 1.0f;
        lanes.throughput.g[lane] = 1.0f;
        lanes.throughput.b[lane] = 1.0f;
        lanes.previous_bsdf_pdf[lane] = 0.5f;
        lanes.active[lane] = 1U;
    }

    renderer3d_path_bounce_x8(&s, &lanes, &lane_rng, environment, 1U);
    for (int lane = 0; lane < 8; lane++) {
        assert_float_near(
            lanes.radiance.r[lane],
            environment.r * expected_weight,
            1e-6f
        );
        assert_float_near(
            lanes.radiance.g[lane],
            environment.g * expected_weight,
            1e-6f
        );
        assert_float_near(
            lanes.radiance.b[lane],
            environment.b * expected_weight,
            1e-6f
        );
    }
}

static void test_renderer3d_path_scalar_inactive(void) {
    puts("Testing renderer3d_path_scalar_inactive");

    const scene s = {0};

    const color background = {0.2f, 0.4f, 0.6f};

    path p = {
        .ray = {
            .origin = {1.0f, 2.0f, 3.0f},
            .direction = {0.0f, 0.0f, -1.0f}
        },
        .throughput = {0.5f, 0.25f, 0.75f},
        .radiance = {0.1f, 0.2f, 0.3f},
        .active = 0
    };

    renderer3d_rng rng;
    renderer3d_rng_seed(&rng, 123U);

    renderer3d_path_bounce(&s, &p, &rng, background, 0U);

    assert(p.active == 0);

    assert_float_near(p.throughput.r, 0.5f, 1e-6f);
    assert_float_near(p.throughput.g, 0.25f, 1e-6f);
    assert_float_near(p.throughput.b, 0.75f, 1e-6f);

    assert_float_near(p.radiance.r, 0.1f, 1e-6f);
    assert_float_near(p.radiance.g, 0.2f, 1e-6f);
    assert_float_near(p.radiance.b, 0.3f, 1e-6f);

    assert(rng.state == 123U);
}

static void test_renderer3d_path_x8_mixed_hits(void) {
    puts("Testing renderer3d_path_x8_mixed_hits");

    scene_sphere sphere = {
        .geometry = {
            .center = {0.0f, 0.0f, -3.0f},
            .radius = 1.0f
        },
        .material = {
            .albedo = {0.8f, 0.4f, 0.2f}
        }
    };

    const scene s = {
        .spheres = &sphere,
        .sphere_count = 1
    };

    const color background = {0.2f, 0.4f, 0.6f};

    pathx8 p = {
        .rays = {
            .origin = {
                .x = {0.0f, 10.0f, 0.0f, 10.0f, 0.0f, 10.0f, 0.0f, 10.0f},
                .y = {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
                .z = {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}
            },
            .direction = {
                .x = {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
                .y = {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
                .z = {-1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f}
            }
        },
        .throughput = {
            .r = {1.0f, 0.5f, 1.0f, 0.5f, 1.0f, 0.5f, 1.0f, 0.5f},
            .g = {1.0f, 0.25f, 1.0f, 0.25f, 1.0f, 0.25f, 1.0f, 0.25f},
            .b = {1.0f, 0.75f, 1.0f, 0.75f, 1.0f, 0.75f, 1.0f, 0.75f}
        },
        .radiance = {
            .r = {0.0f, 0.1f, 0.0f, 0.1f, 0.0f, 0.1f, 0.0f, 0.1f},
            .g = {0.0f, 0.2f, 0.0f, 0.2f, 0.0f, 0.2f, 0.0f, 0.2f},
            .b = {0.0f, 0.3f, 0.0f, 0.3f, 0.0f, 0.3f, 0.0f, 0.3f}
        },
        .active = {1, 1, 1, 1, 1, 1, 1, 1}
    };

    const uint32_t seeds[8] = {
        100U, 200U, 300U, 400U,
        500U, 600U, 700U, 800U
    };

    renderer3d_rngx8 rng;
    renderer3d_rng_seed_x8(&rng, seeds);

    renderer3d_path_bounce_x8(&s, &p, &rng, background, 0U);

    for (int lane = 0; lane < 8; lane++) {
        if (lane % 2 == 0) {
            assert(p.active[lane] == 1);

            assert_float_near(p.throughput.r[lane], 0.8f, 1e-6f);
            assert_float_near(p.throughput.g[lane], 0.4f, 1e-6f);
            assert_float_near(p.throughput.b[lane], 0.2f, 1e-6f);

            assert_float_near(p.rays.origin.z[lane], -1.9999f, 1e-5f);

            const vec3d direction = {
                .x = p.rays.direction.x[lane],
                .y = p.rays.direction.y[lane],
                .z = p.rays.direction.z[lane]
            };

            assert_float_near(vec3d_length(direction), 1.0f, 1e-5f);
            assert(direction.z > 0.0f);

            assert(p.radiance.r[lane] > 0.0f);
            assert(p.radiance.g[lane] > 0.0f);
            assert(p.radiance.b[lane] > 0.0f);

            // Hit lanes consume two random values.
            assert(rng.state[lane] != seeds[lane]);
        } else {
            assert(p.active[lane] == 0);

            assert_float_near(p.throughput.r[lane], 0.5f, 1e-6f);
            assert_float_near(p.throughput.g[lane], 0.25f, 1e-6f);
            assert_float_near(p.throughput.b[lane], 0.75f, 1e-6f);

            assert_float_near(p.rays.origin.x[lane], 10.0f, 1e-6f);
            assert_float_near(p.rays.origin.y[lane], 0.0f, 1e-6f);
            assert_float_near(p.rays.origin.z[lane], 0.0f, 1e-6f);

            assert_float_near(p.radiance.r[lane], 0.2f, 1e-6f);
            assert_float_near(p.radiance.g[lane], 0.3f, 1e-6f);
            assert_float_near(p.radiance.b[lane], 0.75f, 1e-6f);

            // Miss lanes must not consume random values.
            assert(rng.state[lane] == seeds[lane]);
        }
    }
}


static uint32_t renderer3d_test_rng_state_after(
    uint32_t seed,
    uint32_t count
) {
    renderer3d_rng rng;
    renderer3d_rng_seed(&rng, seed);

    for (uint32_t i = 0; i < count; i++) {
        (void)renderer3d_rng_next_float(&rng);
    }

    return rng.state;
}

static void test_renderer3d_path_rr_scalar_survive(void) {
    puts("Testing renderer3d_path_rr_scalar_survive");

    scene_sphere sphere = {
        .geometry = {
            .center = {0.0f, 0.0f, 0.0f},
            .radius = 1000.0f
        },
        .material = {
            .albedo = {0.8f, 0.8f, 0.8f}
        }
    };

    const scene s = {
        .spheres = &sphere,
        .sphere_count = 1
    };

    path p = {
        .ray = {
            .origin = {0.0f, 0.0f, 0.0f},
            .direction = {0.0f, 0.0f, 1.0f}
        },
        .throughput = {1.0f, 1.0f, 1.0f},
        .radiance = {0.0f, 0.0f, 0.0f},
        .active = 1
    };

    renderer3d_rng rng;
    renderer3d_rng_seed(&rng, 2U);

    renderer3d_path_trace(&s, &p, &rng, (color){0}, 3U);

    assert(p.active == 1U);

    // Throughput before roulette is 0.8^3 = 0.512.
    // Surviving roulette divides throughput by 0.512.
    assert_float_near(p.throughput.r, 1.0f, 1e-5f);
    assert_float_near(p.throughput.g, 1.0f, 1e-5f);
    assert_float_near(p.throughput.b, 1.0f, 1e-5f);

    assert(rng.state == renderer3d_test_rng_state_after(2U, 7U));
}

static void test_renderer3d_path_rr_scalar_terminate(void) {
    puts("Testing renderer3d_path_rr_scalar_terminate");

    scene_sphere sphere = {
        .geometry = {
            .center = {0.0f, 0.0f, 0.0f},
            .radius = 1000.0f
        },
        .material = {
            .albedo = {0.8f, 0.8f, 0.8f}
        }
    };

    const scene s = {
        .spheres = &sphere,
        .sphere_count = 1
    };

    path p = {
        .ray = {
            .origin = {0.0f, 0.0f, 0.0f},
            .direction = {0.0f, 0.0f, 1.0f}
        },
        .throughput = {1.0f, 1.0f, 1.0f},
        .radiance = {0.0f, 0.0f, 0.0f},
        .active = 1
    };

    renderer3d_rng rng;
    renderer3d_rng_seed(&rng, 3U);

    renderer3d_path_trace(&s, &p, &rng, (color){0}, 3U);

    assert(p.active == 0U);

    // Terminated paths retain their uncompensated throughput.
    assert_float_near(p.throughput.r, 0.512f, 1e-5f);
    assert_float_near(p.throughput.g, 0.512f, 1e-5f);
    assert_float_near(p.throughput.b, 0.512f, 1e-5f);

    assert(rng.state == renderer3d_test_rng_state_after(3U, 7U));
}

static void test_renderer3d_path_rr_zero_throughput(void) {
    puts("Testing renderer3d_path_rr_zero_throughput");

    scene_sphere sphere = {
        .geometry = {
            .center = {0.0f, 0.0f, 0.0f},
            .radius = 1000.0f
        },
        .material = {
            .albedo = {0.0f, 0.0f, 0.0f}
        }
    };

    const scene s = {
        .spheres = &sphere,
        .sphere_count = 1
    };

    path p = {
        .ray = {
            .origin = {0.0f, 0.0f, 0.0f},
            .direction = {0.0f, 0.0f, 1.0f}
        },
        .throughput = {1.0f, 1.0f, 1.0f},
        .radiance = {0.0f, 0.0f, 0.0f},
        .active = 1
    };

    renderer3d_rng rng;
    renderer3d_rng_seed(&rng, 123U);

    renderer3d_path_trace(&s, &p, &rng, (color){0}, 3U);

    assert(p.active == 0U);

    assert_float_near(p.throughput.r, 0.0f, 1e-6f);
    assert_float_near(p.throughput.g, 0.0f, 1e-6f);
    assert_float_near(p.throughput.b, 0.0f, 1e-6f);

    // Three diffuse bounces consume six random values.
    // Roulette must not consume a seventh value.
    assert(rng.state == renderer3d_test_rng_state_after(123U, 6U));
}

static void test_path_emissive_hit_uses_mis_scalar_and_x8(void) {
    puts("Testing emissive-hit MIS scalar/x8");
    scene_quad light = {
        .geometry = {
            .corner = {-1.0f, 2.0f, -1.0f},
            .u_axis = {2.0f, 0.0f, 0.0f},
            .v_axis = {0.0f, 0.0f, 2.0f}
        },
        .material = {
            .albedo = {0.0f, 0.0f, 0.0f},
            .emission = {5.0f, 2.0f, 1.0f}
        }
    };
    const scene s = {.quads = &light, .quad_count = 1U};

    path scalar = {
        .ray = {
            .origin = {0.0f, 0.0f, 0.0f},
            .direction = {0.0f, 1.0f, 0.0f}
        },
        .throughput = {1.0f, 1.0f, 1.0f},
        .previous_bsdf_pdf = 0.5f,
        .previous_point = {0.0f, 0.0f, 0.0f},
        .previous_delta = 0U,
        .active = 1U
    };
    renderer3d_rng scalar_rng;
    renderer3d_rng_seed(&scalar_rng, 1U);
    renderer3d_path_bounce(&s, &scalar, &scalar_rng, (color){0}, 1U);
    assert_float_near(scalar.radiance.r, 1.0f, 1e-5f);
    assert_float_near(scalar.radiance.g, 0.4f, 1e-5f);
    assert_float_near(scalar.radiance.b, 0.2f, 1e-5f);
    assert(scalar.active == 0U);

    pathx8 lanes = {0};
    const uint32_t seeds[8] = {1U,2U,3U,4U,5U,6U,7U,8U};
    renderer3d_rngx8 lane_rng;
    renderer3d_rng_seed_x8(&lane_rng, seeds);
    for (int lane = 0; lane < 8; lane++) {
        lanes.rays.direction.y[lane] = 1.0f;
        lanes.throughput.r[lane] = 1.0f;
        lanes.throughput.g[lane] = 1.0f;
        lanes.throughput.b[lane] = 1.0f;
        lanes.previous_bsdf_pdf[lane] = 0.5f;
        lanes.active[lane] = 1U;
    }

    renderer3d_path_bounce_x8(
        &s,
        &lanes,
        &lane_rng,
        (color){0},
        1U
    );
    for (int lane = 0; lane < 8; lane++) {
        assert_float_near(lanes.radiance.r[lane], 1.0f, 1e-5f);
        assert_float_near(lanes.radiance.g[lane], 0.4f, 1e-5f);
        assert_float_near(lanes.radiance.b[lane], 0.2f, 1e-5f);
        assert(lanes.active[lane] == 0U);
    }
}

static void test_renderer3d_path_nee_direct_light_scalar(void) {
    puts("Testing renderer3d_path_nee_direct_light_scalar");

    scene_sphere light = {
        .geometry = {
            .center = {0.0f, 2.0f, 0.0f},
            .radius = 0.5f
        },
        .material = {
            .albedo = {0.0f, 0.0f, 0.0f},
            .emission = {10.0f, 10.0f, 10.0f}
        }
    };

    scene_plane floor = {
        .geometry = {
            .point = {0.0f, 0.0f, 0.0f},
            .normal = {0.0f, 1.0f, 0.0f}
        },
        .material = {
            .albedo = {1.0f, 1.0f, 1.0f},
            .emission = {0.0f, 0.0f, 0.0f}
        }
    };

    scene_sphere objects[1] = {light};
    scene_plane planes[1] = {floor};

    const scene s = {
        .spheres = objects,
        .sphere_count = 1,
        .planes = planes,
        .plane_count = 1
    };

    path p = {
        .ray = {
            .origin = {0.0f, 1.0f, 0.0f},
            .direction = {0.0f, -1.0f, 0.0f}
        },
        .throughput = {1.0f, 1.0f, 1.0f},
        .radiance = {0.0f, 0.0f, 0.0f},
        .active = 1
    };

    renderer3d_rng rng;
    renderer3d_rng_seed(&rng, 123U);

    renderer3d_path_bounce(&s, &p, &rng, (color){0.0f, 0.0f, 0.0f}, 1U);

    assert(p.radiance.r > 0.01f);
    assert(p.radiance.g > 0.01f);
    assert(p.radiance.b > 0.01f);
}

static void test_renderer3d_path_nee_no_double_count_primary_hit(void) {
    puts("Testing renderer3d_path_nee_no_double_count_primary_hit");

    scene_sphere light = {
        .geometry = {
            .center = {0.0f, 0.0f, -2.0f},
            .radius = 1.0f
        },
        .material = {
            .albedo = {0.0f, 0.0f, 0.0f},
            .emission = {2.0f, 3.0f, 4.0f}
        }
    };

    scene_sphere objects[1] = {light};
    const scene s = {
        .spheres = objects,
        .sphere_count = 1
    };

    path p = {
        .ray = {
            .origin = {0.0f, 0.0f, 0.0f},
            .direction = {0.0f, 0.0f, -1.0f}
        },
        .throughput = {1.0f, 1.0f, 1.0f},
        .radiance = {0.0f, 0.0f, 0.0f},
        .active = 1
    };

    renderer3d_rng rng;
    renderer3d_rng_seed(&rng, 1U);

    renderer3d_path_bounce(&s, &p, &rng, (color){0.0f, 0.0f, 0.0f}, 0U);

    assert_float_near(p.radiance.r, 2.0f, 1e-5f);
    assert_float_near(p.radiance.g, 3.0f, 1e-5f);
    assert_float_near(p.radiance.b, 4.0f, 1e-5f);
    assert(p.active == 0U);
}

static void test_renderer3d_path_rr_x8(void) {
    puts("Testing renderer3d_path_rr_x8");

    scene_sphere sphere = {
        .geometry = {
            .center = {0.0f, 0.0f, 0.0f},
            .radius = 1000.0f
        },
        .material = {
            .albedo = {0.8f, 0.8f, 0.8f}
        }
    };

    const scene s = {
        .spheres = &sphere,
        .sphere_count = 1
    };

    pathx8 p = {
        .throughput = {
            .r = {1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f},
            .g = {1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f},
            .b = {1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f}
        },
        .active = {1, 1, 1, 1, 1, 1, 1, 0}
    };

    for (int lane = 0; lane < 8; lane++) {
        p.rays.origin.x[lane] = 0.0f;
        p.rays.origin.y[lane] = 0.0f;
        p.rays.origin.z[lane] = 0.0f;

        p.rays.direction.x[lane] = 0.0f;
        p.rays.direction.y[lane] = 0.0f;
        p.rays.direction.z[lane] = 1.0f;

        p.radiance.r[lane] = 0.0f;
        p.radiance.g[lane] = 0.0f;
        p.radiance.b[lane] = 0.0f;
    }

    const uint32_t seeds[8] = {
        2U, 3U, 2U, 3U, 2U, 3U, 2U, 800U
    };

    renderer3d_rngx8 rng;
    renderer3d_rng_seed_x8(&rng, seeds);

    renderer3d_path_trace_x8(
        &s,
        &p,
        &rng,
        (color){0},
        3U
    );

    for (int lane = 0; lane < 7; lane++) {
        if (lane % 2 == 0) {
            assert(p.active[lane] == 1U);

            assert_float_near(
                p.throughput.r[lane],
                1.0f,
                1e-5f
            );
            assert_float_near(
                p.throughput.g[lane],
                1.0f,
                1e-5f
            );
            assert_float_near(
                p.throughput.b[lane],
                1.0f,
                1e-5f
            );
        } else {
            assert(p.active[lane] == 0U);

            assert_float_near(
                p.throughput.r[lane],
                0.512f,
                1e-5f
            );
            assert_float_near(
                p.throughput.g[lane],
                0.512f,
                1e-5f
            );
            assert_float_near(
                p.throughput.b[lane],
                0.512f,
                1e-5f
            );
        }

        assert(
            rng.state[lane] ==
            renderer3d_test_rng_state_after(seeds[lane], 7U)
        );
    }

    // Inactive lane must not consume any random values.
    assert(p.active[7] == 0U);
    assert(rng.state[7] == seeds[7]);
}

void test_renderer3d_path(void);
void test_renderer3d_path(void) {
    puts("Testing renderer3d_path");

    test_renderer3d_path_scalar_hit();
    test_renderer3d_path_scalar_miss();
    test_blue_noise_material_bounces_scalar_and_x8();
    test_environment_mis_weight_scalar_and_x8();
    test_renderer3d_path_scalar_inactive();
    test_renderer3d_path_x8_mixed_hits();
    test_renderer3d_path_rr_scalar_survive();
    test_renderer3d_path_rr_scalar_terminate();
    test_renderer3d_path_rr_zero_throughput();
    test_renderer3d_path_rr_x8();
    test_path_emissive_hit_uses_mis_scalar_and_x8();
    test_renderer3d_path_nee_direct_light_scalar();
    test_renderer3d_path_nee_no_double_count_primary_hit();
}