
#include <assert.h>
#include <stdio.h>

#include <renderer3d/shadow/directional.h>
#include <renderer3d/scene/types.h>
#include <renderer3d/hit/types.h>

static void test_shadow_directional_unblocked(void) {
    puts("Testing directional shadow unblocked");

    scene s = {0};

    hit_record record = {
        .hit = 1,
        .point = {0.0f, 0.0f, 0.0f},
        .normal = {0.0f, 0.0f, 1.0f}
    };

    directional_light light = {
        .direction = {0.0f, 0.0f, -1.0f},
        .c = {1.0f, 1.0f, 1.0f}
    };

    assert(shadow_directional(&s, &record, light) == 0);
}

static void test_shadow_directional_blocked(void) {
    puts("Testing directional shadow blocked");

    scene_sphere blocker = {
        .geometry = {
            .center = {0.0f, 0.0f, 2.0f},
            .radius = 0.5f
        }
    };

    scene s = {
        .spheres = &blocker,
        .sphere_count = 1U
    };

    hit_record record = {
        .hit = 1,
        .point = {0.0f, 0.0f, 0.0f},
        .normal = {0.0f, 0.0f, 1.0f}
    };

    directional_light light = {
        .direction = {0.0f, 0.0f, -1.0f},
        .c = {1.0f, 1.0f, 1.0f}
    };

    assert(shadow_directional(&s, &record, light) == 1);
}

static void test_shadow_directional_backside_plane(void) {
    puts("Testing directional shadow backside plane");

    scene_plane plane = {
        .geometry = {
            .point = {0.0f, 0.0f, 0.0f},
            .normal = {0.0f, 0.0f, 1.0f}
        }
    };

    scene s = {
        .planes = &plane,
        .plane_count = 1U
    };

    hit_record record = {
        .hit = 1,
        .point = {0.0f, 0.0f, 0.0f},
        .normal = {0.0f, 0.0f, -1.0f}
    };

    directional_light light = {
        .direction = {0.0f, 0.0f, -1.0f},
        .c = {1.0f, 1.0f, 1.0f}
    };

    assert(shadow_directional(&s, &record, light) == 0);
}

static void test_shadow_directional_x8(void) {
    puts("Testing directional shadow x8");

    scene_sphere blocker = {
        .geometry = {
            .center = {0.0f, 0.0f, 2.0f},
            .radius = 0.5f
        }
    };

    scene s = {
        .spheres = &blocker,
        .sphere_count = 1U
    };

    hit_recordx8 records = {0};

    for (size_t lane = 0U; lane < 8U; lane++) {
        records.hit[lane] = 1;
        records.point.x[lane] = (lane == 0U) ? 0.0f : 3.0f;
        records.point.y[lane] = 0.0f;
        records.point.z[lane] = 0.0f;

        records.normal.x[lane] = 0.0f;
        records.normal.y[lane] = 0.0f;
        records.normal.z[lane] = 1.0f;
    }

    directional_lightx8 light = {0};

    for (size_t lane = 0U; lane < 8U; lane++) {
        light.direction.x[lane] = 0.0f;
        light.direction.y[lane] = 0.0f;
        light.direction.z[lane] = -1.0f;

        light.c.r[lane] = 1.0f;
        light.c.g[lane] = 1.0f;
        light.c.b[lane] = 1.0f;
    }

    int shadowed[8] = {0};

    shadow_directional_x8(
        &s,
        &records,
        &light,
        shadowed
    );

    assert(shadowed[0] == 1);

    for (size_t lane = 1U; lane < 8U; lane++) {
        assert(shadowed[lane] == 0);
    }
}

static void test_shadow_directional_x8_inactive_lanes(void) {
    puts("Testing directional shadow x8 inactive lanes");

    scene s = {0};

    hit_recordx8 records = {0};
    directional_lightx8 light = {0};

    for (size_t lane = 0U; lane < 8U; lane++) {
        light.direction.z[lane] = -1.0f;
    }

    records.hit[0] = 1;
    records.hit[3] = 1;
    records.hit[7] = 1;

    int shadowed[8] = {0};

    shadow_directional_x8(
        &s,
        &records,
        &light,
        shadowed
    );

    for (size_t lane = 0U; lane < 8U; lane++) {
        assert(shadowed[lane] == 0);
    }
}
void test_renderer3d_shadow_directional(void);
void test_renderer3d_shadow_directional(void) {
    test_shadow_directional_unblocked();
    test_shadow_directional_blocked();
    test_shadow_directional_backside_plane();
    test_shadow_directional_x8();
    test_shadow_directional_x8_inactive_lanes();
}
