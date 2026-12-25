
#include <assert.h>
#include <float.h>
#include <stdio.h>

#include <geometry3d/types.h>
#include <renderer3d/scene/scene.h>
#include <renderer3d/scene/intersect.h>
#include <renderer3d/hit/types.h>
#include <vec3d/comp.h>

/* Scalar sphere intersection */

static void test_scene_intersect_sphere(void) {
    scene s = scene_create();

    const material mat = {
        .albedo = {1.0f, 0.0f, 0.0f}
    };

    assert(scene_add_sphere(
        &s,
        (sphere3d){{0.0f, 0.0f, 0.0f}, 1.0f},
        mat
    ));

    hit_record record;

    ray3d ray = {
        {0.0f, 0.0f, -3.0f},
        {0.0f, 0.0f, 1.0f}
    };

    assert(scene_intersect_ray(&s, ray, &record) == 1);

    assert(record.hit == 1);
    assert(record.object_type == SCENE_OBJECT_SPHERE);
    assert(record.object_index == 0);

    assert_near(record.t, 2.0f);
    check_vec3d(record.point, (vec3d){0.0f, 0.0f, -1.0f});
    check_vec3d(record.normal, (vec3d){0.0f, 0.0f, -1.0f});

    assert_near(record.mat.albedo.r, 1.0f);
    assert_near(record.mat.albedo.g, 0.0f);
    assert_near(record.mat.albedo.b, 0.0f);

    ray.origin = (vec3d){3.0f, 0.0f, -3.0f};

    assert(scene_intersect_ray(&s, ray, &record) == 0);
    assert(record.hit == 0);

    scene_destroy(&s);
}

/* Scalar plane intersection */

static void test_scene_intersect_plane(void) {
    scene s = scene_create();

    const material mat = {
        .albedo = {0.0f, 1.0f, 0.0f}
    };

    assert(scene_add_plane(
        &s,
        (plane3d){
            {0.0f, 0.0f, 0.0f},
            {0.0f, 0.0f, 1.0f}
        },
        mat
    ));

    hit_record record;

    ray3d ray = {
        {0.0f, 0.0f, -2.0f},
        {0.0f, 0.0f, 1.0f}
    };

    assert(scene_intersect_ray(&s, ray, &record) == 1);

    assert(record.hit == 1);
    assert(record.object_type == SCENE_OBJECT_PLANE);
    assert(record.object_index == 0);

    assert_near(record.t, 2.0f);
    check_vec3d(record.point, (vec3d){0.0f, 0.0f, 0.0f});
    check_vec3d(record.normal, (vec3d){0.0f, 0.0f, 1.0f});

    assert_near(record.mat.albedo.r, 0.0f);
    assert_near(record.mat.albedo.g, 1.0f);
    assert_near(record.mat.albedo.b, 0.0f);

    ray.direction = (vec3d){1.0f, 0.0f, 0.0f};

    assert(scene_intersect_ray(&s, ray, &record) == 0);
    assert(record.hit == 0);

    scene_destroy(&s);
}

/* Closest intersection */

static void test_scene_intersect_closest(void) {
    scene s = scene_create();

    const material sphere_mat = {
        .albedo = {1.0f, 0.0f, 0.0f}
    };

    const material plane_mat = {
        .albedo = {0.0f, 1.0f, 0.0f}
    };

    assert(scene_add_sphere(
        &s,
        (sphere3d){{0.0f, 0.0f, 0.0f}, 1.0f},
        sphere_mat
    ));

    assert(scene_add_plane(
        &s,
        (plane3d){
            {0.0f, 0.0f, -2.0f},
            {0.0f, 0.0f, 1.0f}
        },
        plane_mat
    ));

    const ray3d ray = {
        {0.0f, 0.0f, -4.0f},
        {0.0f, 0.0f, 1.0f}
    };

    hit_record record;

    assert(scene_intersect_ray(&s, ray, &record) == 1);

    assert(record.hit == 1);
    assert(record.object_type == SCENE_OBJECT_PLANE);
    assert(record.object_index == 0);

    assert_near(record.t, 2.0f);

    scene_destroy(&s);
}

/* SIMD sphere intersection */

static void test_scene_intersect_spheres_x8(void) {
    scene s = scene_create();

    const material mat = {
        .albedo = {1.0f, 0.0f, 0.0f}
    };

    assert(scene_add_sphere(
        &s,
        (sphere3d){{0.0f, 0.0f, 0.0f}, 1.0f},
        mat
    ));

    const ray3dx8 rays = {
        .origin = {
            {0.0f, 0.5f, 2.0f, 0.0f, -0.5f, 1.5f, 0.0f, 0.0f},
            {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
            {-3.0f, -3.0f, -3.0f, -3.0f, -3.0f, -3.0f, -3.0f, -3.0f}
        },
        .direction = {
            {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
            {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
            {1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f}
        }
    };

    const int expected_hit[8] = {
        1, 1, 0, 1, 1, 0, 1, 1
    };

    const float expected_t[8] = {
        2.0f,
        2.1339746f,
        0.0f,
        2.0f,
        2.1339746f,
        0.0f,
        2.0f,
        2.0f
    };

    const float expected_normal_z[8] = {
        -1.0f,
        -0.8660254f,
        0.0f,
        -1.0f,
        -0.8660254f,
        0.0f,
        -1.0f,
        -1.0f
    };

    hit_recordx8 records;

    scene_intersect_ray_x8(&s, &rays, &records);

    for (int i = 0; i < 8; i++) {
        assert(records.hit[i] == expected_hit[i]);

        if (expected_hit[i]) {
            assert(records.object_type[i] == SCENE_OBJECT_SPHERE);
            assert(records.object_index[i] == 0);
            assert_near(records.t[i], expected_t[i]);
            assert_near(records.normal.z[i], expected_normal_z[i]);
            assert_near(records.mat[i].albedo.r, 1.0f);
        }
    }

    scene_destroy(&s);
}

/* SIMD plane intersection */
static void test_scene_intersect_planes_x8(void) {
    scene s = scene_create();

    const material mat = {
        .albedo = {0.0f, 1.0f, 0.0f}
    };

    assert(scene_add_plane(
        &s,
        (plane3d){
            {0.0f, 0.0f, 0.0f},
            {0.0f, 0.0f, 1.0f}
        },
        mat
    ));

    const ray3dx8 rays = {
        .origin = {
            {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
            {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
            {-2.0f, -2.0f, -2.0f, 2.0f, -2.0f, -2.0f, -2.0f, -2.0f}
        },
        .direction = {
            {0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
            {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
            {1.0f, 1.0f, 1.0f, 1.0f, -1.0f, 1.0f, 1.0f, 1.0f}
        }
    };

    const int expected_hit[8] = {
        1, 1, 1, 0, 0, 1, 1, 1
    };

    hit_recordx8 records;

    scene_intersect_ray_x8(&s, &rays, &records);

    for (int i = 0; i < 8; i++) {
        assert(records.hit[i] == expected_hit[i]);

        if (expected_hit[i]) {
            assert(records.object_type[i] == SCENE_OBJECT_PLANE);
            assert(records.object_index[i] == 0);
            assert_near(records.t[i], 2.0f);
            assert_near(records.normal.z[i], 1.0f);
            assert_near(records.mat[i].albedo.g, 1.0f);
        }
    }

    scene_destroy(&s);
}

/* Test runner */
void test_scene_intersect(void);

void test_scene_intersect(void) {
    puts("Testing scene sphere intersection");
    test_scene_intersect_sphere();

    puts("Testing scene plane intersection");
    test_scene_intersect_plane();

    puts("Testing scene closest intersection");
    test_scene_intersect_closest();

    puts("Testing scene sphere intersection x8");
    test_scene_intersect_spheres_x8();

    puts("Testing scene plane intersection x8");
    test_scene_intersect_planes_x8();
}
