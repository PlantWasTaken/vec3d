#include <assert.h>
#include <stdio.h>
#include <math.h>

#include <renderer3d/scene/scene.h>
#include <renderer3d/path/nee.h>
#include <renderer3d/random/random.h>
#include <renderer3d/hit/types.h>
#include <geometry3d/types.h>
#include <geometry3d/torus.h>
#include <rt2constants.h>
#include <vec3d/generate.h>

static void assert_true(int cond) { assert(cond); }

static void test_nee_quad_light_contributes(void) {
    puts("Testing NEE quad light contributes");
    scene s = scene_create();
    material light_mat = {{0,0,0},{5,5,5},MATERIAL_DIFFUSE,1.0f};
    material diffuse = {{0.8f,0.8f,0.8f},{0,0,0},MATERIAL_DIFFUSE,1.0f};
    scene_add_quad(&s, (quad3d){{-1.0f, 2.0f, -1.0f},{2.0f,0,0},{0,0,2.0f}}, light_mat);
    hit_record rec = {0};
    rec.hit = 1; rec.object_type = SCENE_OBJECT_SPHERE; rec.object_index = 99;
    rec.point = (vec3d){0.0f,0.0f,0.0f}; rec.normal = (vec3d){0,1,0}; rec.mat = diffuse;
    path p = {0};
    p.throughput = (color){1,1,1};
    p.radiance = (color){0,0,0};
    p.active = 1;
    renderer3d_rng rng; renderer3d_rng_seed(&rng, 123u);
    renderer3d_path_nee_quads(&s, &rec, rec.point, rec.normal, &p, &rng);
    assert_true(p.radiance.r > 0.0f);
    scene_destroy(&s);
}

static void test_mis_weights_and_emissive_pdf(void) {
    puts("Testing MIS weights and emissive light PDF");
    assert(fabsf(renderer3d_path_mis_weight(1.0f, 1.0f) - 0.5f) < 1e-6f);
    assert(fabsf(renderer3d_path_mis_weight(2.0f, 1.0f) - 0.8f) < 1e-6f);
    assert(fabsf(renderer3d_path_mis_weight(1.0f, 2.0f) - 0.2f) < 1e-6f);
    assert(fabsf(renderer3d_path_mis_weight(0.0f, 1.0f)) < 1e-6f);

    scene s = scene_create();
    const material light_mat =
        {{0,0,0},{5,4,3},MATERIAL_DIFFUSE,1.0f};
    const quad3d geometry = {
        .corner = {-1.0f, 2.0f, -1.0f},
        .u_axis = {2.0f, 0.0f, 0.0f},
        .v_axis = {0.0f, 0.0f, 2.0f}
    };
    scene_add_quad(&s, geometry, light_mat);

    const hit_record light_hit = {
        .hit = 1,
        .object_type = SCENE_OBJECT_QUAD,
        .object_index = 0U,
        .point = {0.0f, 2.0f, 0.0f},
        .normal = {0.0f, -1.0f, 0.0f},
        .mat = light_mat
    };
    const float pdf = renderer3d_path_light_pdf(
        &s,
        &light_hit,
        (vec3d){0.0f, 0.0f, 0.0f}
    );
    assert(fabsf(pdf - 1.0f) < 1e-6f);
    scene_destroy(&s);

    scene_torus torus_light = {
        .geometry = {
            .center = {0.0f, 0.0f, 0.0f},
            .axis = {0.0f, 0.0f, 1.0f},
            .radius = 2.0f,
            .minor_radius = 0.5f
        },
        .material = light_mat
    };
    const scene torus_scene = {
        .tori = &torus_light,
        .torus_count = 1U
    };
    const vec3d torus_point = torus3d_random_on_surface(
        torus_light.geometry,
        (vec3d){0.0f, 0.0f, 0.0f}
    );
    const hit_record torus_hit = {
        .hit = 1,
        .object_type = SCENE_OBJECT_TORUS,
        .object_index = 0U,
        .point = torus_point,
        .normal = {1.0f, 0.0f, 0.0f},
        .mat = light_mat
    };
    const float torus_pdf = renderer3d_path_light_pdf(
        &torus_scene,
        &torus_hit,
        (vec3d){5.5f, 0.0f, 0.0f}
    );
    assert(fabsf(torus_pdf - 9.0f / (torus3d_area(torus_light.geometry) * 1.25f)) < 1e-6f);
}

static void test_nee_environment_contributes(void) {
    puts("Testing environment NEE contributes");
    const scene s = {0};
    const material diffuse =
        {{0.8f,0.6f,0.4f},{0,0,0},MATERIAL_DIFFUSE,1.0f};
    path p = {
        .throughput = {1.0f, 1.0f, 1.0f},
        .radiance = {0.0f, 0.0f, 0.0f},
        .active = 1U
    };
    renderer3d_rng rng;
    renderer3d_rng_seed(&rng, 91U);

    renderer3d_path_nee_environment(
        &s,
        (vec3d){0.0f, 0.0f, 0.0f},
        (vec3d){0.0f, 1.0f, 0.0f},
        &p,
        &rng,
        (color){0.5f, 0.4f, 0.3f},
        &diffuse
    );

    assert(p.radiance.r > 0.0f);
    assert(p.radiance.g > 0.0f);
    assert(p.radiance.b > 0.0f);
}

static void test_nee_all_includes_annulus(void) {
    puts("Testing NEE all includes annulus");
    scene s = scene_create();
    material light_mat = {{0,0,0},{4,4,4},MATERIAL_DIFFUSE,1.0f};
    material diffuse = {{1,1,1},{0,0,0},MATERIAL_DIFFUSE,1.0f};
    scene_add_annulus(&s, (annulus3d){{0,2,0},{0,-1,0},0.2f,1.0f}, light_mat);
    hit_record rec = {0};
    rec.hit = 1; rec.object_type = SCENE_OBJECT_SPHERE; rec.object_index = 99;
    rec.point = (vec3d){0.0f,0.0f,0.0f}; rec.normal = (vec3d){0,1,0}; rec.mat = diffuse;
    path p = {0}; p.throughput=(color){1,1,1}; p.active=1;
    renderer3d_rng rng; renderer3d_rng_seed(&rng, 7u);
    renderer3d_path_nee_all(&s, &rec, rec.point, rec.normal, &p, &rng);
    assert_true(p.radiance.r > 0.0f);
    scene_destroy(&s);
}

void test_renderer3d_nee_shapes(void);
void test_renderer3d_nee_shapes(void) {
    puts("Testing renderer3d NEE shapes");
    test_nee_quad_light_contributes();
    test_mis_weights_and_emissive_pdf();
    test_nee_environment_contributes();
    test_nee_all_includes_annulus();
}
