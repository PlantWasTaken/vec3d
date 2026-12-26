#include <stdio.h>
#include <assert.h>
#include <math.h>

#include <renderer3d/scene/scene.h>
#include <renderer3d/scene/intersect.h>

void test_scene_intersect_new_shapes(void);

static void assert_near_local(float a, float b) {
    assert(fabsf(a - b) < 1e-3f);
}

static void test_scene_disk(void) {
    puts("Testing scene intersect disk");
    scene s = scene_create();
    material mat = {{1,0,0},{0,0,0},MATERIAL_DIFFUSE,1.0f};
    scene_add_disk(&s, (disk3d){{0,0,-5},{0,0,1},2.0f}, mat);
    hit_record rec = {0}; rec.t = 1e30f;
    assert(scene_intersect_ray(&s, (ray3d){{0,0,0},{0,0,-1}}, &rec) == 1);
    assert(rec.object_type == SCENE_OBJECT_DISK);
    assert_near_local(rec.t, 5.0f);
    scene_destroy(&s);
}

static void test_scene_rectangle(void) {
    puts("Testing scene intersect rectangle");
    scene s = scene_create();
    material mat = {{1,0,0},{0,0,0},MATERIAL_DIFFUSE,1.0f};
    scene_add_rectangle(&s, (rectangle3d){{0,0,-5},{1,0,0},{0,1,0}}, mat);
    hit_record rec = {0}; rec.t = 1e30f;
    assert(scene_intersect_ray(&s, (ray3d){{0.5f,0.5f,0},{0,0,-1}}, &rec) == 1);
    assert(rec.object_type == SCENE_OBJECT_RECTANGLE);
    assert_near_local(rec.t, 5.0f);
    scene_destroy(&s);
}

static void test_scene_triangle(void) {
    puts("Testing scene intersect triangle");
    scene s = scene_create();
    material mat = {{1,0,0},{0,0,0},MATERIAL_DIFFUSE,1.0f};
    scene_add_triangle(&s, (triangle3d){{-1,-1,-5},{1,-1,-5},{0,1,-5}}, mat);
    hit_record rec = {0}; rec.t = 1e30f;
    assert(scene_intersect_ray(&s, (ray3d){{0,0,0},{0,0,-1}}, &rec) == 1);
    assert(rec.object_type == SCENE_OBJECT_TRIANGLE);
    assert_near_local(rec.t, 5.0f);
    scene_destroy(&s);
}

static void test_scene_cylinder(void) {
    puts("Testing scene intersect cylinder");
    scene s = scene_create();
    material mat = {{1,0,0},{0,0,0},MATERIAL_DIFFUSE,1.0f};
    scene_add_cylinder(&s, (cylinder3d){{0,0,-5},{0,1,0},1.0f,2.0f}, mat);
    hit_record rec = {0}; rec.t = 1e30f;
    assert(scene_intersect_ray(&s, (ray3d){{2,0,-5},{-1,0,0}}, &rec) == 1);
    assert(rec.object_type == SCENE_OBJECT_CYLINDER);
    assert_near_local(rec.t, 1.0f);
    scene_destroy(&s);
}

static void test_scene_cone(void) {
    puts("Testing scene intersect cone");
    scene s = scene_create();
    material mat = {{1,0,0},{0,0,0},MATERIAL_DIFFUSE,1.0f};
    scene_add_cone(&s, (cone3d){{0,0,-5},{0,1,0},1.0f,2.0f}, mat);
    hit_record rec = {0}; rec.t = 1e30f;
    assert(scene_intersect_ray(&s, (ray3d){{0,-1,-5},{0,1,0}}, &rec) == 1);
    assert(rec.object_type == SCENE_OBJECT_CONE);
    assert_near_local(rec.t, 1.0f);
    scene_destroy(&s);
}

static void test_scene_capsule(void) {
    puts("Testing scene intersect capsule");
    scene s = scene_create();
    material mat = {{1,0,0},{0,0,0},MATERIAL_DIFFUSE,1.0f};
    scene_add_capsule(&s, (capsule3d){{0,-1,-5},{0,1,-5},0.5f}, mat);
    hit_record rec = {0}; rec.t = 1e30f;
    assert(scene_intersect_ray(&s, (ray3d){{2,0,-5},{-1,0,0}}, &rec) == 1);
    assert(rec.object_type == SCENE_OBJECT_CAPSULE);
    assert_near_local(rec.t, 1.5f);
    scene_destroy(&s);
}

static void test_scene_torus(void) {
    puts("Testing scene intersect torus");
    scene s = scene_create();
    material mat = {{1,0,0},{0,0,0},MATERIAL_DIFFUSE,1.0f};
    scene_add_torus(&s, (torus3d){{0,0,-5},{0,1,0},2.0f,0.5f}, mat);
    hit_record rec = {0}; rec.t = 1e30f;
    assert(scene_intersect_ray(&s, (ray3d){{3,0,-5},{-1,0,0}}, &rec) == 1);
    assert(rec.object_type == SCENE_OBJECT_TORUS);
    assert(rec.t > 0.0f);
    scene_destroy(&s);
}


static void test_scene_aabb(void) {
    puts("Testing scene intersect aabb");
    scene s = scene_create();
    material mat = {{1,0,0},{0,0,0},MATERIAL_DIFFUSE,1.0f};
    scene_add_aabb(&s, (aabb3d){{-1,-1,-6},{1,1,-4}}, mat);
    hit_record rec = {0}; rec.t = 1e30f;
    assert(scene_intersect_ray(&s, (ray3d){{0,0,0},{0,0,-1}}, &rec) == 1);
    assert(rec.object_type == SCENE_OBJECT_AABB);
    assert_near_local(rec.t, 4.0f);
    scene_destroy(&s);
}

static void test_scene_annulus(void) {
    puts("Testing scene intersect annulus");
    scene s = scene_create();
    material mat = {{1,0,0},{0,0,0},MATERIAL_DIFFUSE,1.0f};
    scene_add_annulus(&s, (annulus3d){{0,0,-5},{0,0,1},1.0f,2.0f}, mat);
    hit_record rec = {0}; rec.t = 1e30f;
    assert(scene_intersect_ray(&s, (ray3d){{1.5f,0,0},{0,0,-1}}, &rec) == 1);
    assert(rec.object_type == SCENE_OBJECT_ANNULUS);
    assert_near_local(rec.t, 5.0f);
    scene_destroy(&s);
}

static void test_scene_quad(void) {
    puts("Testing scene intersect quad");
    scene s = scene_create();
    material mat = {{1,0,0},{0,0,0},MATERIAL_DIFFUSE,1.0f};
    scene_add_quad(&s, (quad3d){{-1,-1,-5},{2,0,0},{0,2,0}}, mat);
    hit_record rec = {0}; rec.t = 1e30f;
    assert(scene_intersect_ray(&s, (ray3d){{0,0,0},{0,0,-1}}, &rec) == 1);
    assert(rec.object_type == SCENE_OBJECT_QUAD);
    assert_near_local(rec.t, 5.0f);
    scene_destroy(&s);
}
void test_scene_intersect_new_shapes(void) {
    test_scene_disk();
    test_scene_rectangle();
    test_scene_triangle();
    test_scene_cylinder();
    test_scene_cone();
    test_scene_capsule();
    test_scene_torus();
    test_scene_aabb();
    test_scene_annulus();
    test_scene_quad();
}
