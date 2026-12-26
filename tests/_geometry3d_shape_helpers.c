#include <assert.h>
#include <stdio.h>
#include <math.h>

#include <geometry3d/sphere.h>
#include <geometry3d/disk.h>
#include <geometry3d/annulus.h>
#include <geometry3d/rectangle.h>
#include <geometry3d/quad.h>
#include <geometry3d/triangle.h>
#include <geometry3d/cylinder.h>
#include <geometry3d/cone.h>
#include <geometry3d/capsule.h>
#include <geometry3d/torus.h>
#include <geometry3d/aabb.h>
#include <rt2constants.h>

static void assert_near(float a, float b) {
    assert(fabsf(a - b) < 1e-3f);
}

static void test_sphere_geom(void) {
    sphere3d s = {{0,0,0}, 2.0f};
    assert_near(sphere3d_area(s), 4.0f * PI * 4.0f);
    assert_near(sphere3d_volume(s), (4.0f / 3.0f) * PI * 8.0f);
    sphere3dx8 sx = {0};
    for (int i=0;i<8;i++) sx.radius[i]=2.0f;
    float a[8], v[8];
    sphere3dx8_area(&sx, a); sphere3dx8_volume(&sx, v);
    for (int i=0;i<8;i++) { assert_near(a[i], 4.0f*PI*4.0f); assert_near(v[i], (4.0f/3.0f)*PI*8.0f); }
}

static void test_disk_annulus_geom(void) {
    disk3d d = {{0,0,0},{0,0,1},2.0f};
    annulus3d an = {{0,0,0},{0,0,1},1.0f,2.0f};
    assert_near(disk3d_area(d), PI*4.0f);
    assert_near(disk3d_volume(d), 0.0f);
    assert_near(annulus3d_area(an), PI*(4.0f-1.0f));
    assert_near(annulus3d_volume(an), 0.0f);
}

static void test_rect_quad_triangle_geom(void) {
    rectangle3d r = {{0,0,0},{1,0,0},{0,2,0}};
    quad3d q = {{0,0,0},{1,0,0},{0,2,0}};
    triangle3d t = {{0,0,0},{1,0,0},{0,2,0}};
    assert_near(rectangle3d_area(r), 4.0f * 1.0f * 2.0f);
    assert_near(quad3d_area(q), 2.0f);
    assert_near(triangle3d_area(t), 1.0f);
    assert_near(rectangle3d_volume(r), 0.0f);
    assert_near(quad3d_volume(q), 0.0f);
    assert_near(triangle3d_volume(t), 0.0f);
}

static void test_cylinder_cone_capsule_torus_aabb_geom(void) {
    cylinder3d cy = {{0,0,0},{0,1,0},1.0f,2.0f};
    cone3d co = {{0,0,0},{0,1,0},1.0f,2.0f};
    capsule3d ca = {{0,0,0},{0,2,0},1.0f};
    torus3d to = {{0,0,0},{0,1,0},2.0f,0.5f};
    aabb3d box = {{0,0,0},{1,2,3}};
    assert_near(cylinder3d_area(cy), 2.0f*PI*1.0f*(1.0f+2.0f));
    assert_near(cylinder3d_volume(cy), PI*1.0f*1.0f*2.0f);
    assert_near(cone3d_area(co), PI*1.0f*(1.0f + sqrtf(1.0f+4.0f)));
    assert_near(cone3d_volume(co), (1.0f/3.0f)*PI*1.0f*2.0f);
    assert_near(capsule3d_area(ca), 2.0f*PI*1.0f*(2.0f*1.0f+2.0f));
    assert_near(capsule3d_volume(ca), PI*1.0f*1.0f*(2.0f + (4.0f/3.0f)*1.0f));
    assert_near(torus3d_area(to), 4.0f*PI*PI*2.0f*0.5f);
    assert_near(torus3d_volume(to), 2.0f*PI*PI*2.0f*0.5f*0.5f);
    assert_near(aabb3d_area(box), 2.0f*(2.0f+3.0f+6.0f));
    assert_near(aabb3d_volume(box), 6.0f);
}

void test_geometry3d_shape_helpers(void);
void test_geometry3d_shape_helpers(void) {
    puts("Testing geometry3d shape helpers");
    test_sphere_geom();
    test_disk_annulus_geom();
    test_rect_quad_triangle_geom();
    test_cylinder_cone_capsule_torus_aabb_geom();
}
