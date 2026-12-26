#include <stdio.h>
#include <math.h>
#include <assert.h>

#include <geometry3d/intersect/disk.h>
#include <geometry3d/intersect/rectangle.h>
#include <geometry3d/intersect/triangle.h>
#include <geometry3d/intersect/cylinder.h>
#include <geometry3d/intersect/cone.h>
#include <geometry3d/intersect/capsule.h>
#include <geometry3d/intersect/torus.h>
#include <geometry3d/intersect/aabb.h>
#include <geometry3d/intersect/annulus.h>
#include <geometry3d/intersect/quad.h>
#include <vec3d/vec3d.h>
#include <vec3d/comp.h>
#include <rt2constants.h>

void test_geometry3d_new_shapes(void);

static vec3dx8 pack_vec3dx8(const vec3d v[8]) {
    vec3dx8 r;
    for (int i = 0; i < 8; ++i) {
        r.x[i] = v[i].x;
        r.y[i] = v[i].y;
        r.z[i] = v[i].z;
    }
    return r;
}

static ray3dx8 pack_ray3dx8(const ray3d rays[8]) {
    ray3dx8 r;
    for (int i = 0; i < 8; ++i) {
        r.origin.x[i] = rays[i].origin.x;
        r.origin.y[i] = rays[i].origin.y;
        r.origin.z[i] = rays[i].origin.z;
        r.direction.x[i] = rays[i].direction.x;
        r.direction.y[i] = rays[i].direction.y;
        r.direction.z[i] = rays[i].direction.z;
    }
    return r;
}

static void test_disk_intersect(void) {
    puts("Testing disk3d intersect");

    disk3d disk = {{0.0f, 0.0f, -5.0f}, {0.0f, 0.0f, 1.0f}, 2.0f};
    ray3d hit_ray = {{0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, -1.0f}};
    ray3d miss_ray = {{3.0f, 0.0f, 0.0f}, {0.0f, 0.0f, -1.0f}};
    float t = 0.0f;

    assert(disk3d_intersect_ray(disk, hit_ray, &t) == 1);
    assert_near(t, 5.0f);
    assert(disk3d_intersect_ray(disk, miss_ray, &t) == 0);

    vec3d centers[8]; vec3d normals[8]; ray3d rays[8]; int expected_hit[8]; float expected_t[8];
    for (int i = 0; i < 8; ++i) {
        centers[i] = disk.center;
        normals[i] = disk.normal;
        rays[i] = (i % 2 == 0) ? hit_ray : miss_ray;
        expected_hit[i] = (i % 2 == 0) ? 1 : 0;
        expected_t[i] = (i % 2 == 0) ? 5.0f : 0.0f;
    }
    disk3dx8 dx8;
    dx8.center = pack_vec3dx8(centers);
    dx8.normal = pack_vec3dx8(normals);
    for (int i = 0; i < 8; ++i) dx8.radius[i] = disk.radius;
    ray3dx8 rx8 = pack_ray3dx8(rays);
    int hit[8]; float tx8[8];
    disk3dx8_intersect_ray(&dx8, &rx8, hit, tx8);
    for (int i = 0; i < 8; ++i) {
        assert(hit[i] == expected_hit[i]);
        assert_near(tx8[i], expected_t[i]);
    }
}

static void test_rectangle_intersect(void) {
    puts("Testing rectangle3d intersect");

    rectangle3d rect = {{0.0f, 0.0f, -5.0f}, {1.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f}};
    ray3d hit_ray = {{0.5f, 0.5f, 0.0f}, {0.0f, 0.0f, -1.0f}};
    ray3d miss_ray = {{1.5f, 0.0f, 0.0f}, {0.0f, 0.0f, -1.0f}};
    float t = 0.0f;

    assert(rectangle3d_intersect_ray(rect, hit_ray, &t) == 1);
    assert_near(t, 5.0f);
    assert(rectangle3d_intersect_ray(rect, miss_ray, &t) == 0);

    vec3d centers[8], us[8], vs[8]; ray3d rays[8];
    for (int i = 0; i < 8; ++i) { centers[i] = rect.center; us[i] = rect.u_axis; vs[i] = rect.v_axis; rays[i] = (i % 2 == 0) ? hit_ray : miss_ray; }
    rectangle3dx8 rx = {pack_vec3dx8(centers), pack_vec3dx8(us), pack_vec3dx8(vs)};
    ray3dx8 r8 = pack_ray3dx8(rays);
    int hit[8]; float tx8[8];
    rectangle3dx8_intersect_ray(&rx, &r8, hit, tx8);
    for (int i = 0; i < 8; ++i) { assert(hit[i] == ((i % 2 == 0) ? 1 : 0)); assert_near(tx8[i], (i % 2 == 0) ? 5.0f : 0.0f); }
}

static void test_triangle_intersect(void) {
    puts("Testing triangle3d intersect");

    triangle3d tri = {{-1.0f, -1.0f, -5.0f}, {1.0f, -1.0f, -5.0f}, {0.0f, 1.0f, -5.0f}};
    ray3d hit_ray = {{0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, -1.0f}};
    ray3d miss_ray = {{2.0f, 2.0f, 0.0f}, {0.0f, 0.0f, -1.0f}};
    float t = 0.0f;

    assert(triangle3d_intersect_ray(tri, hit_ray, &t) == 1);
    assert_near(t, 5.0f);
    assert(triangle3d_intersect_ray(tri, miss_ray, &t) == 0);

    vec3d a[8], b[8], c[8]; ray3d rays[8];
    for (int i = 0; i < 8; ++i) { a[i] = tri.a; b[i] = tri.b; c[i] = tri.c; rays[i] = (i % 2 == 0) ? hit_ray : miss_ray; }
    triangle3dx8 tx = {pack_vec3dx8(a), pack_vec3dx8(b), pack_vec3dx8(c)};
    ray3dx8 r8 = pack_ray3dx8(rays);
    int hit[8]; float out_t[8];
    triangle3dx8_intersect_ray(&tx, &r8, hit, out_t);
    for (int i = 0; i < 8; ++i) { assert(hit[i] == ((i % 2 == 0) ? 1 : 0)); assert_near(out_t[i], (i % 2 == 0) ? 5.0f : 0.0f); }
}

static void test_cylinder_intersect(void) {
    puts("Testing cylinder3d intersect");

    cylinder3d cyl = {{0.0f, 0.0f, -5.0f}, {0.0f, 1.0f, 0.0f}, 1.0f, 2.0f};
    ray3d hit_side = {{2.0f, 0.0f, -5.0f}, {-1.0f, 0.0f, 0.0f}};
    ray3d hit_cap = {{0.0f, 2.0f, -5.0f}, {0.0f, -1.0f, 0.0f}};
    ray3d miss = {{2.0f, 2.0f, -5.0f}, {-1.0f, 0.0f, 0.0f}};
    float t = 0.0f;

    assert(cylinder3d_intersect_ray(cyl, hit_side, &t) == 1);
    assert_near(t, 1.0f);
    assert(cylinder3d_intersect_ray(cyl, hit_cap, &t) == 1);
    assert_near(t, 1.0f);
    assert(cylinder3d_intersect_ray(cyl, miss, &t) == 0);

    vec3d centers[8], axes[8]; ray3d rays[8];
    for (int i = 0; i < 8; ++i) { centers[i] = cyl.center; axes[i] = cyl.axis; rays[i] = (i % 3 == 0) ? hit_side : ((i % 3 == 1) ? hit_cap : miss); }
    cylinder3dx8 cx; cx.center = pack_vec3dx8(centers); cx.axis = pack_vec3dx8(axes);
    for (int i = 0; i < 8; ++i) { cx.radius[i] = cyl.radius; cx.height[i] = cyl.height; }
    ray3dx8 r8 = pack_ray3dx8(rays);
    int hit[8]; float out[8];
    cylinder3dx8_intersect_ray(&cx, &r8, hit, out);
    for (int i = 0; i < 8; ++i) {
        int eh = (i % 3 == 2) ? 0 : 1;
        assert(hit[i] == eh);
        if (eh) assert_near(out[i], 1.0f);
    }
}

static void test_cone_intersect(void) {
    puts("Testing cone3d intersect");

    cone3d cone = {{0.0f, 0.0f, -5.0f}, {0.0f, 1.0f, 0.0f}, 1.0f, 2.0f};
    ray3d hit_base = {{0.0f, -1.0f, -5.0f}, {0.0f, 1.0f, 0.0f}};
    ray3d miss = {{2.0f, 3.0f, -5.0f}, {-1.0f, 0.0f, 0.0f}};
    float t = 0.0f;

    assert(cone3d_intersect_ray(cone, hit_base, &t) == 1);
    assert_near(t, 1.0f);
    assert(cone3d_intersect_ray(cone, miss, &t) == 0);

    vec3d centers[8], axes[8]; ray3d rays[8];
    for (int i = 0; i < 8; ++i) { centers[i] = cone.center; axes[i] = cone.axis; rays[i] = (i % 2 == 0) ? hit_base : miss; }
    cone3dx8 cx; cx.center = pack_vec3dx8(centers); cx.axis = pack_vec3dx8(axes);
    for (int i = 0; i < 8; ++i) { cx.radius[i] = cone.radius; cx.height[i] = cone.height; }
    ray3dx8 r8 = pack_ray3dx8(rays); int hit[8]; float out[8];
    cone3dx8_intersect_ray(&cx, &r8, hit, out);
    for (int i = 0; i < 8; ++i) { assert(hit[i] == ((i % 2 == 0) ? 1 : 0)); if (i % 2 == 0) assert_near(out[i], 1.0f); }
}

static void test_capsule_intersect(void) {
    puts("Testing capsule3d intersect");

    capsule3d cap = {{0.0f, -1.0f, -5.0f}, {0.0f, 1.0f, -5.0f}, 0.5f};
    ray3d hit = {{2.0f, 0.0f, -5.0f}, {-1.0f, 0.0f, 0.0f}};
    ray3d miss = {{2.0f, 3.0f, -5.0f}, {-1.0f, 0.0f, 0.0f}};
    float t = 0.0f;

    assert(capsule3d_intersect_ray(cap, hit, &t) == 1);
    assert_near(t, 1.5f);
    assert(capsule3d_intersect_ray(cap, miss, &t) == 0);

    vec3d a[8], b[8]; ray3d rays[8];
    for (int i = 0; i < 8; ++i) { a[i] = cap.a; b[i] = cap.b; rays[i] = (i % 2 == 0) ? hit : miss; }
    capsule3dx8 cx; cx.a = pack_vec3dx8(a); cx.b = pack_vec3dx8(b); for (int i = 0; i < 8; ++i) cx.radius[i] = cap.radius;
    ray3dx8 r8 = pack_ray3dx8(rays); int hits[8]; float out[8];
    capsule3dx8_intersect_ray(&cx, &r8, hits, out);
    for (int i = 0; i < 8; ++i) { assert(hits[i] == ((i % 2 == 0) ? 1 : 0)); if (i % 2 == 0) assert_near(out[i], 1.5f); }
}

static void test_torus_intersect(void) {
    puts("Testing torus3d intersect");

    torus3d torus = {{0.0f, 0.0f, -5.0f}, {0.0f, 1.0f, 0.0f}, 2.0f, 0.5f};
    ray3d hit = {{3.0f, 0.0f, -5.0f}, {-1.0f, 0.0f, 0.0f}};
    ray3d miss = {{0.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f}};
    float t = 0.0f;

    assert(torus3d_intersect_ray(torus, hit, &t) == 1);
    assert(t > 0.0f);
    assert(torus3d_intersect_ray(torus, miss, &t) == 0);

    vec3d centers[8], axes[8]; ray3d rays[8];
    for (int i = 0; i < 8; ++i) { centers[i] = torus.center; axes[i] = torus.axis; rays[i] = (i % 2 == 0) ? hit : miss; }
    torus3dx8 tx; tx.center = pack_vec3dx8(centers); tx.axis = pack_vec3dx8(axes);
    for (int i = 0; i < 8; ++i) { tx.radius[i] = torus.radius; tx.minor_radius[i] = torus.minor_radius; }
    ray3dx8 r8 = pack_ray3dx8(rays); int hits[8]; float out[8];
    torus3dx8_intersect_ray(&tx, &r8, hits, out);
    for (int i = 0; i < 8; ++i) {
        assert(hits[i] == ((i % 2 == 0) ? 1 : 0));
        if (i % 2 == 0) assert(out[i] > 0.0f);
    }
}



static void test_aabb_intersect(void) {
    puts("Testing aabb3d intersect");

    aabb3d box = {{-1.0f, -1.0f, -6.0f}, {1.0f, 1.0f, -4.0f}};
    ray3d hit_ray = {{0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, -1.0f}};
    ray3d miss_ray = {{2.0f, 0.0f, 0.0f}, {0.0f, 0.0f, -1.0f}};
    float t = 0.0f;

    assert(aabb3d_intersect_ray(box, hit_ray, &t) == 1);
    assert_near(t, 4.0f);
    assert(aabb3d_intersect_ray(box, miss_ray, &t) == 0);

    vec3d mins[8], maxs[8]; ray3d rays[8];
    for (int i = 0; i < 8; ++i) { mins[i] = box.min; maxs[i] = box.max; rays[i] = (i % 2 == 0) ? hit_ray : miss_ray; }
    aabb3dx8 bx; bx.min = pack_vec3dx8(mins); bx.max = pack_vec3dx8(maxs);
    ray3dx8 r8 = pack_ray3dx8(rays);
    int hit[8]; float out[8];
    aabb3dx8_intersect_ray(&bx, &r8, hit, out);
    for (int i = 0; i < 8; ++i) { assert(hit[i] == ((i % 2 == 0) ? 1 : 0)); if (i % 2 == 0) assert_near(out[i], 4.0f); }
}

static void test_annulus_intersect(void) {
    puts("Testing annulus3d intersect");

    annulus3d annulus = {{0.0f, 0.0f, -5.0f}, {0.0f, 0.0f, 1.0f}, 1.0f, 2.0f};
    ray3d hit_ray = {{1.5f, 0.0f, 0.0f}, {0.0f, 0.0f, -1.0f}};
    ray3d miss_center = {{0.2f, 0.0f, 0.0f}, {0.0f, 0.0f, -1.0f}};
    ray3d miss_outer = {{3.0f, 0.0f, 0.0f}, {0.0f, 0.0f, -1.0f}};
    float t = 0.0f;

    assert(annulus3d_intersect_ray(annulus, hit_ray, &t) == 1);
    assert_near(t, 5.0f);
    assert(annulus3d_intersect_ray(annulus, miss_center, &t) == 0);
    assert(annulus3d_intersect_ray(annulus, miss_outer, &t) == 0);

    vec3d centers[8], normals[8]; ray3d rays[8];
    for (int i = 0; i < 8; ++i) {
        centers[i] = annulus.center; normals[i] = annulus.normal;
        rays[i] = (i % 3 == 0) ? hit_ray : ((i % 3 == 1) ? miss_center : miss_outer);
    }
    annulus3dx8 ax; ax.center = pack_vec3dx8(centers); ax.normal = pack_vec3dx8(normals);
    for (int i = 0; i < 8; ++i) { ax.inner_radius[i] = annulus.inner_radius; ax.outer_radius[i] = annulus.outer_radius; }
    ray3dx8 r8 = pack_ray3dx8(rays);
    int hit[8]; float out[8];
    annulus3dx8_intersect_ray(&ax, &r8, hit, out);
    for (int i = 0; i < 8; ++i) {
        int eh = (i % 3 == 0) ? 1 : 0;
        assert(hit[i] == eh);
        if (eh) assert_near(out[i], 5.0f);
    }
}

static void test_quad_intersect(void) {
    puts("Testing quad3d intersect");

    quad3d quad = {{-1.0f, -1.0f, -5.0f}, {2.0f, 0.0f, 0.0f}, {0.0f, 2.0f, 0.0f}};
    ray3d hit_ray = {{0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, -1.0f}};
    ray3d miss_ray = {{2.0f, 0.0f, 0.0f}, {0.0f, 0.0f, -1.0f}};
    float t = 0.0f;

    assert(quad3d_intersect_ray(quad, hit_ray, &t) == 1);
    assert_near(t, 5.0f);
    assert(quad3d_intersect_ray(quad, miss_ray, &t) == 0);

    vec3d corners[8], us[8], vs[8]; ray3d rays[8];
    for (int i = 0; i < 8; ++i) { corners[i] = quad.corner; us[i] = quad.u_axis; vs[i] = quad.v_axis; rays[i] = (i % 2 == 0) ? hit_ray : miss_ray; }
    quad3dx8 qx; qx.corner = pack_vec3dx8(corners); qx.u_axis = pack_vec3dx8(us); qx.v_axis = pack_vec3dx8(vs);
    ray3dx8 r8 = pack_ray3dx8(rays);
    int hit[8]; float out[8];
    quad3dx8_intersect_ray(&qx, &r8, hit, out);
    for (int i = 0; i < 8; ++i) { assert(hit[i] == ((i % 2 == 0) ? 1 : 0)); if (i % 2 == 0) assert_near(out[i], 5.0f); }
}
void test_geometry3d_new_shapes(void) {
    test_disk_intersect();
    test_rectangle_intersect();
    test_triangle_intersect();
    test_cylinder_intersect();
    test_cone_intersect();
    test_capsule_intersect();
    test_torus_intersect();
    test_aabb_intersect();
    test_annulus_intersect();
    test_quad_intersect();
}
