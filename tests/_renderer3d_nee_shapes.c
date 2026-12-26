#include <assert.h>
#include <stdio.h>
#include <math.h>

#include <renderer3d/scene/scene.h>
#include <renderer3d/path/nee.h>
#include <renderer3d/random/random.h>
#include <renderer3d/hit/types.h>
#include <geometry3d/types.h>

static void assert_true(int cond) { assert(cond); }

static void test_nee_quad_light_contributes(void) {
    puts("Testing NEE quad light contributes");
    scene s = scene_create();
    material light_mat = {{0,0,0},{5,5,5}};
    material diffuse = {{0.8f,0.8f,0.8f},{0,0,0}};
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

static void test_nee_all_includes_annulus(void) {
    puts("Testing NEE all includes annulus");
    scene s = scene_create();
    material light_mat = {{0,0,0},{4,4,4}};
    material diffuse = {{1,1,1},{0,0,0}};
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
    test_nee_all_includes_annulus();
}
