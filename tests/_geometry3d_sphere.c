
#include <stdio.h>
#include <math.h>
#include <assert.h>

#include <geometry3d/sphere.h>
#include <geometry3d/intersect/sphere.h>

#include <vec3d/vec3d.h>
#include <vec3d/comp.h>

#include <rt2constants.h>

/* Helpers */

static vec3dx8 pack_vec3dx8(const vec3d v[8]) {
    vec3dx8 r;

    for (int i = 0; i < 8; ++i) {
        r.x[i] = v[i].x;
        r.y[i] = v[i].y;
        r.z[i] = v[i].z;
    }

    return r;
}

static void check_vec3dx8_lanes(const vec3dx8 *actual, const vec3d expected[8]) {
    for (int i = 0; i < 8; ++i) {
        assert_near(actual->x[i], expected[i].x);
        assert_near(actual->y[i], expected[i].y);
        assert_near(actual->z[i], expected[i].z);
    }
}

/* Construction */

static void test_sphere_from_center_radius(void) {
    vec3d center = {1.0f, 2.0f, 3.0f};
    sphere3d sphere = sphere3d_from_center_radius(center, 4.0f);

    check_vec3d(sphere.center, center);
    assert_near(sphere.radius, 4.0f);

    vec3d centers[8] = {
        {0.0f, 0.0f, 0.0f},
        {1.0f, 2.0f, 3.0f},
        {2.0f, 3.0f, 4.0f},
        {3.0f, 4.0f, 5.0f},
        {4.0f, 5.0f, 6.0f},
        {5.0f, 6.0f, 7.0f},
        {6.0f, 7.0f, 8.0f},
        {7.0f, 8.0f, 9.0f}
    };

    float radii[8] = {
        1.0f, 2.0f, 3.0f, 4.0f,
        5.0f, 6.0f, 7.0f, 8.0f
    };

    vec3dx8 center_x8 = pack_vec3dx8(centers);
    sphere3dx8 sphere_x8;

    sphere3dx8_from_center_radius(&center_x8, radii, &sphere_x8);

    check_vec3dx8_lanes(&sphere_x8.center, centers);

    for (int i = 0; i < 8; ++i) {
        assert_near(sphere_x8.radius[i], radii[i]);
    }
}

/* Area */

static void test_sphere_area(void) {
    sphere3d sphere = sphere3d_from_center_radius(
        (vec3d){0.0f, 0.0f, 0.0f},
        2.0f
    );

    assert_near(sphere3d_area(sphere), 16.0f * PI);

    float radii[8] = {
        1.0f, 2.0f, 3.0f, 4.0f,
        5.0f, 6.0f, 7.0f, 8.0f
    };

    sphere3dx8 sphere_x8 = {0};

    for (int i = 0; i < 8; ++i) {
        sphere_x8.radius[i] = radii[i];
    }

    float result[8];
    sphere3dx8_area(&sphere_x8, result);

    for (int i = 0; i < 8; ++i) {
        assert_near(result[i], 4.0f * PI * radii[i] * radii[i]);
    }
}

/* Volume */

static void test_sphere_volume(void) {
    sphere3d sphere = sphere3d_from_center_radius(
        (vec3d){0.0f, 0.0f, 0.0f},
        2.0f
    );

    assert_near(
        sphere3d_volume(sphere),
        (4.0f / 3.0f) * PI * 8.0f
    );

    float radii[8] = {
        1.0f, 2.0f, 3.0f, 4.0f,
        5.0f, 6.0f, 7.0f, 8.0f
    };

    sphere3dx8 sphere_x8 = {0};

    for (int i = 0; i < 8; ++i) {
        sphere_x8.radius[i] = radii[i];
    }

    float result[8];
    sphere3dx8_volume(&sphere_x8, result);

    for (int i = 0; i < 8; ++i) {
        assert_near(
            result[i],
            (4.0f / 3.0f) * PI * radii[i] * radii[i] * radii[i]
        );
    }
}

/* Surface distance */

static void test_sphere_surface_distance(void) {
    sphere3d sphere = sphere3d_from_center_radius(
        (vec3d){0.0f, 0.0f, 0.0f},
        2.0f
    );

    assert_near(
        sphere3d_surface_distance(sphere, (vec3d){4.0f, 0.0f, 0.0f}),
        2.0f
    );

    assert_near(
        sphere3d_surface_distance(sphere, (vec3d){1.0f, 0.0f, 0.0f}),
        -1.0f
    );

    assert_near(
        sphere3d_surface_distance(sphere, (vec3d){2.0f, 0.0f, 0.0f}),
        0.0f
    );

    vec3d points[8] = {
        {4.0f, 0.0f, 0.0f},
        {1.0f, 0.0f, 0.0f},
        {2.0f, 0.0f, 0.0f},
        {0.0f, 3.0f, 0.0f},
        {0.0f, 0.0f, 0.0f},
        {0.0f, 0.0f, 4.0f},
        {0.0f, 0.0f, 1.0f},
        {0.0f, 0.0f, 2.0f}
    };

    float radii[8] = {
        2.0f, 2.0f, 2.0f, 2.0f,
        2.0f, 2.0f, 2.0f, 2.0f
    };

    float expected[8] = {
        2.0f, -1.0f, 0.0f, 1.0f,
        -2.0f, 2.0f, -1.0f, 0.0f
    };

    sphere3dx8 sphere_x8 = {0};
    vec3dx8 point_x8 = pack_vec3dx8(points);

    for (int i = 0; i < 8; ++i) {
        sphere_x8.radius[i] = radii[i];
    }

    float result[8];
    sphere3dx8_surface_distance(&sphere_x8, &point_x8, result);

    for (int i = 0; i < 8; ++i) {
        assert_near(result[i], expected[i]);
    }
}

/* Closest point */

static void test_sphere_closest_point(void) {
    sphere3d sphere = sphere3d_from_center_radius(
        (vec3d){0.0f, 0.0f, 0.0f},
        2.0f
    );

    check_vec3d(
        sphere3d_closest_point(sphere, (vec3d){4.0f, 0.0f, 0.0f}),
        (vec3d){2.0f, 0.0f, 0.0f}
    );

    check_vec3d(
        sphere3d_closest_point(sphere, (vec3d){1.0f, 0.0f, 0.0f}),
        (vec3d){1.0f, 0.0f, 0.0f}
    );

    check_vec3d(
        sphere3d_closest_point(sphere, (vec3d){0.0f, 0.0f, 0.0f}),
        (vec3d){0.0f, 0.0f, 0.0f}
    );

    vec3d points[8] = {
        {4.0f, 0.0f, 0.0f},
        {0.0f, 4.0f, 0.0f},
        {0.0f, 0.0f, 4.0f},
        {1.0f, 0.0f, 0.0f},
        {0.0f, 1.0f, 0.0f},
        {0.0f, 0.0f, 1.0f},
        {0.0f, 0.0f, 0.0f},
        {2.0f, 0.0f, 0.0f}
    };

    vec3d expected[8] = {
        {2.0f, 0.0f, 0.0f},
        {0.0f, 2.0f, 0.0f},
        {0.0f, 0.0f, 2.0f},
        {1.0f, 0.0f, 0.0f},
        {0.0f, 1.0f, 0.0f},
        {0.0f, 0.0f, 1.0f},
        {0.0f, 0.0f, 0.0f},
        {2.0f, 0.0f, 0.0f}
    };

    sphere3dx8 sphere_x8 = {0};
    vec3dx8 point_x8 = pack_vec3dx8(points);

    for (int i = 0; i < 8; ++i) {
        sphere_x8.radius[i] = 2.0f;
    }

    vec3dx8 result;
    sphere3dx8_closest_point(&sphere_x8, &point_x8, &result);

    check_vec3dx8_lanes(&result, expected);
}

/* Contains point */

static void test_sphere_contains_point(void) {
    sphere3d sphere = sphere3d_from_center_radius(
        (vec3d){0.0f, 0.0f, 0.0f},
        2.0f
    );

    assert(sphere3d_contains_point(sphere, (vec3d){0.0f, 0.0f, 0.0f}));
    assert(sphere3d_contains_point(sphere, (vec3d){1.0f, 0.0f, 0.0f}));
    assert(sphere3d_contains_point(sphere, (vec3d){2.0f, 0.0f, 0.0f}));
    assert(!sphere3d_contains_point(sphere, (vec3d){3.0f, 0.0f, 0.0f}));

    vec3d points[8] = {
        {0.0f, 0.0f, 0.0f},
        {1.0f, 0.0f, 0.0f},
        {2.0f, 0.0f, 0.0f},
        {3.0f, 0.0f, 0.0f},
        {0.0f, 2.0f, 0.0f},
        {0.0f, 0.0f, 2.0f},
        {0.0f, 0.0f, 3.0f},
        {1.0f, 1.0f, 1.0f}
    };

    int expected[8] = {1, 1, 1, 0, 1, 1, 0, 1};

    sphere3dx8 sphere_x8 = {0};
    vec3dx8 point_x8 = pack_vec3dx8(points);

    for (int i = 0; i < 8; ++i) {
        sphere_x8.radius[i] = 2.0f;
    }

    int result[8];
    sphere3dx8_contains_point(&sphere_x8, &point_x8, result);

    for (int i = 0; i < 8; ++i) {
        assert(result[i] == expected[i]);
    }
}

/* Contains sphere */

static void test_sphere_contains_sphere(void) {
    sphere3d a = sphere3d_from_center_radius(
        (vec3d){0.0f, 0.0f, 0.0f},
        5.0f
    );

    sphere3d b = sphere3d_from_center_radius(
        (vec3d){1.0f, 0.0f, 0.0f},
        2.0f
    );

    sphere3d c = sphere3d_from_center_radius(
        (vec3d){4.0f, 0.0f, 0.0f},
        2.0f
    );

    assert(sphere3d_contains_sphere(a, b));
    assert(!sphere3d_contains_sphere(a, c));

    sphere3d d = sphere3d_from_center_radius(
        (vec3d){3.0f, 0.0f, 0.0f},
        2.0f
    );

    assert(sphere3d_contains_sphere(a, d));

    sphere3d e = sphere3d_from_center_radius(
        (vec3d){0.0f, 0.0f, 0.0f},
        5.0f
    );

    assert(sphere3d_contains_sphere(a, e));

    vec3d centers_a[8] = {
        {0.0f, 0.0f, 0.0f},
        {0.0f, 0.0f, 0.0f},
        {0.0f, 0.0f, 0.0f},
        {0.0f, 0.0f, 0.0f},
        {0.0f, 0.0f, 0.0f},
        {0.0f, 0.0f, 0.0f},
        {0.0f, 0.0f, 0.0f},
        {0.0f, 0.0f, 0.0f}
    };

    vec3d centers_b[8] = {
        {1.0f, 0.0f, 0.0f},
        {3.0f, 0.0f, 0.0f},
        {4.0f, 0.0f, 0.0f},
        {0.0f, 0.0f, 0.0f},
        {0.0f, 0.0f, 0.0f},
        {6.0f, 0.0f, 0.0f},
        {2.0f, 0.0f, 0.0f},
        {0.0f, 0.0f, 0.0f}
    };

    float radii_a[8] = {5.0f, 5.0f, 5.0f, 5.0f, 5.0f, 5.0f, 2.0f, 5.0f};
    float radii_b[8] = {2.0f, 2.0f, 2.0f, 5.0f, 6.0f, 1.0f, 1.0f, 5.0f};

    int expected[8] = {1, 1, 0, 1, 0, 0, 0, 1};

    sphere3dx8 sphere_a = {0};
    sphere3dx8 sphere_b = {0};

    sphere_a.center = pack_vec3dx8(centers_a);
    sphere_b.center = pack_vec3dx8(centers_b);

    for (int i = 0; i < 8; ++i) {
        sphere_a.radius[i] = radii_a[i];
        sphere_b.radius[i] = radii_b[i];
    }

    int result[8];
    sphere3dx8_contains_sphere(&sphere_a, &sphere_b, result);

    for (int i = 0; i < 8; ++i) {
        assert(result[i] == expected[i]);
    }
}


/* Ray intersection */
static void test_sphere_intersect_ray(void) {
    sphere3d sphere = sphere3d_from_center_radius(
        (vec3d){0.0f, 0.0f, 0.0f},
        1.0f
    );

    float t;

    /* Normal hit. */
    ray3d ray = {
        {0.0f, 0.0f, -3.0f},
        {0.0f, 0.0f, 1.0f}
    };

    assert(sphere3d_intersect_ray(sphere, ray, &t));
    assert_near(t, 2.0f);

    /* Ray starts inside the sphere. */
    ray = (ray3d){
        {0.0f, 0.0f, 0.0f},
        {0.0f, 0.0f, 1.0f}
    };

    assert(sphere3d_intersect_ray(sphere, ray, &t));
    assert_near(t, 1.0f);

    /* Tangent hit. */
    ray = (ray3d){
        {1.0f, 0.0f, -3.0f},
        {0.0f, 0.0f, 1.0f}
    };

    assert(sphere3d_intersect_ray(sphere, ray, &t));
    assert_near(t, 3.0f);

    /* Miss. */
    ray = (ray3d){
        {2.0f, 0.0f, -3.0f},
        {0.0f, 0.0f, 1.0f}
    };

    assert(!sphere3d_intersect_ray(sphere, ray, &t));
    assert_near(t, 0.0f);

    /* Sphere is behind the ray. */
    ray = (ray3d){
        {0.0f, 0.0f, 3.0f},
        {0.0f, 0.0f, 1.0f}
    };

    assert(!sphere3d_intersect_ray(sphere, ray, &t));
    assert_near(t, 0.0f);

    /* Non-unit direction. */
    ray = (ray3d){
        {0.0f, 0.0f, -3.0f},
        {0.0f, 0.0f, 2.0f}
    };

    assert(sphere3d_intersect_ray(sphere, ray, &t));
    assert_near(t, 1.0f);

    /* Zero direction. */
    ray = (ray3d){
        {0.0f, 0.0f, -3.0f},
        {0.0f, 0.0f, 0.0f}
    };

    assert(!sphere3d_intersect_ray(sphere, ray, &t));
    assert_near(t, 0.0f);

    /* Origin on the surface, pointing outward: reject t = 0. */
    ray = (ray3d){
        {0.0f, 0.0f, -1.0f},
        {0.0f, 0.0f, -1.0f}
    };

    assert(!sphere3d_intersect_ray(sphere, ray, &t));
    assert_near(t, 0.0f);

    /* Near intersection closer than EPSILON: use the far intersection. */
    ray = (ray3d){
        {0.0f, 0.0f, -1.0f - EPSILON * 0.5f},
        {0.0f, 0.0f, 1.0f}
    };

    assert(sphere3d_intersect_ray(sphere, ray, &t));
    assert_near(t, 2.0f);

    /* Near intersection farther than EPSILON: accept the near root. */
    ray = (ray3d){
        {0.0f, 0.0f, -1.0f - EPSILON * 2.0f},
        {0.0f, 0.0f, 1.0f}
    };

    assert(sphere3d_intersect_ray(sphere, ray, &t));
    assert_near(t, EPSILON * 2.0f);
}

static void test_sphere_intersect_ray_x8(void) {
    vec3d centers[8] = {
        {0.0f, 0.0f, 0.0f},
        {0.0f, 0.0f, 0.0f},
        {0.0f, 0.0f, 0.0f},
        {0.0f, 0.0f, 0.0f},
        {0.0f, 0.0f, 0.0f},
        {0.0f, 0.0f, 0.0f},
        {0.0f, 0.0f, 0.0f},
        {0.0f, 0.0f, 0.0f}
    };

    vec3d origins[8] = {
        {0.0f, 0.0f, -3.0f},
        {0.0f, 0.0f, 0.0f},
        {1.0f, 0.0f, -3.0f},
        {2.0f, 0.0f, -3.0f},
        {0.0f, 0.0f, 3.0f},
        {0.0f, 0.0f, -3.0f},
        {0.0f, 0.0f, -1.0f - EPSILON * 0.5f},
        {0.0f, 0.0f, -1.0f - EPSILON * 2.0f}
    };

    vec3d directions[8] = {
        {0.0f, 0.0f, 1.0f},
        {0.0f, 0.0f, 1.0f},
        {0.0f, 0.0f, 1.0f},
        {0.0f, 0.0f, 1.0f},
        {0.0f, 0.0f, 1.0f},
        {0.0f, 0.0f, 2.0f},
        {0.0f, 0.0f, 1.0f},
        {0.0f, 0.0f, 1.0f}
    };

    float radii[8] = {
        1.0f, 1.0f, 1.0f, 1.0f,
        1.0f, 1.0f, 1.0f, 1.0f
    };

    const int expected_hit[8] = {
        1, 1, 1, 0, 0, 1, 1, 1
    };

    const float expected_t[8] = {
        2.0f,
        1.0f,
        3.0f,
        0.0f,
        0.0f,
        1.0f,
        2.0f,
        EPSILON * 2.0f
    };

    sphere3dx8 sphere = {0};
    sphere.center = pack_vec3dx8(centers);

    for (int i = 0; i < 8; ++i) {
        sphere.radius[i] = radii[i];
    }

    ray3dx8 ray = {0};
    ray.origin = pack_vec3dx8(origins);
    ray.direction = pack_vec3dx8(directions);

    int hit[8];
    float t[8];

    sphere3dx8_intersect_ray(&sphere, &ray, hit, t);

    for (int i = 0; i < 8; ++i) {
        assert(hit[i] == expected_hit[i]);
        assert_near(t[i], expected_t[i]);
    }
}

static void test_sphere_surface_normal_at(void) {
    const sphere3d sphere = {
        .center = {0.0f, 0.0f, 0.0f},
        .radius = 2.0f
    };

    const vec3d points[6] = {
        {2.0f, 0.0f, 0.0f},
        {-2.0f, 0.0f, 0.0f},
        {0.0f, 2.0f, 0.0f},
        {0.0f, -2.0f, 0.0f},
        {0.0f, 0.0f, 2.0f},
        {0.0f, 0.0f, -2.0f}
    };

    const vec3d expected[6] = {
        {1.0f, 0.0f, 0.0f},
        {-1.0f, 0.0f, 0.0f},
        {0.0f, 1.0f, 0.0f},
        {0.0f, -1.0f, 0.0f},
        {0.0f, 0.0f, 1.0f},
        {0.0f, 0.0f, -1.0f}
    };

    for (int i = 0; i < 6; ++i) {
        const vec3d normal = sphere3d_surface_normal_at(
            sphere,
            points[i]
        );

        check_vec3d(normal, expected[i]);
        assert_near(vec3d_length(normal), 1.0f);
    }
}

static void test_sphere_surface_normal_at_x8(void) {
    const vec3d centers[8] = {
        {0.0f, 0.0f, 0.0f},
        {0.0f, 0.0f, 0.0f},
        {0.0f, 0.0f, 0.0f},
        {0.0f, 0.0f, 0.0f},
        {0.0f, 0.0f, 0.0f},
        {0.0f, 0.0f, 0.0f},
        {0.0f, 0.0f, 0.0f},
        {0.0f, 0.0f, 0.0f}
    };

    const vec3d points[8] = {
        {2.0f, 0.0f, 0.0f},
        {-2.0f, 0.0f, 0.0f},
        {0.0f, 2.0f, 0.0f},
        {0.0f, -2.0f, 0.0f},
        {0.0f, 0.0f, 2.0f},
        {0.0f, 0.0f, -2.0f},
        {1.41421356f, 1.41421356f, 0.0f},
        {0.0f, 1.41421356f, 1.41421356f}
    };

    const vec3d expected[8] = {
        {1.0f, 0.0f, 0.0f},
        {-1.0f, 0.0f, 0.0f},
        {0.0f, 1.0f, 0.0f},
        {0.0f, -1.0f, 0.0f},
        {0.0f, 0.0f, 1.0f},
        {0.0f, 0.0f, -1.0f},
        {0.70710678f, 0.70710678f, 0.0f},
        {0.0f, 0.70710678f, 0.70710678f}
    };

    sphere3dx8 sphere = {0};
    sphere.center = pack_vec3dx8(centers);

    for (int i = 0; i < 8; ++i) {
        sphere.radius[i] = 2.0f;
    }

    const vec3dx8 packed_points = pack_vec3dx8(points);
    vec3dx8 normals;

    sphere3dx8_surface_normal_at(
        &sphere,
        &packed_points,
        &normals
    );

    const vec3d unpacked[8] = {
        {normals.x[0], normals.y[0], normals.z[0]},
        {normals.x[1], normals.y[1], normals.z[1]},
        {normals.x[2], normals.y[2], normals.z[2]},
        {normals.x[3], normals.y[3], normals.z[3]},
        {normals.x[4], normals.y[4], normals.z[4]},
        {normals.x[5], normals.y[5], normals.z[5]},
        {normals.x[6], normals.y[6], normals.z[6]},
        {normals.x[7], normals.y[7], normals.z[7]}
    };

    for (int i = 0; i < 8; ++i) {
        check_vec3d(unpacked[i], expected[i]);
        assert_near(vec3d_length(unpacked[i]), 1.0f);
    }
}

/* Test runner */

void test_geometry3d_sphere(void);

void test_geometry3d_sphere(void) {
    puts("Testing sphere construction");
    test_sphere_from_center_radius();

    puts("Testing sphere area");
    test_sphere_area();

    puts("Testing sphere volume");
    test_sphere_volume();

    puts("Testing sphere surface distance");
    test_sphere_surface_distance();

    puts("Testing sphere closest point");
    test_sphere_closest_point();

    puts("Testing sphere contains point");
    test_sphere_contains_point();

    puts("Testing sphere contains sphere");
    test_sphere_contains_sphere();

    puts("Testing scalar ray-sphere intersection");
    test_sphere_intersect_ray();

    puts("Testing SIMD ray-sphere intersection");
    test_sphere_intersect_ray_x8();

    puts("Testing scalar sphere surface normal");
    test_sphere_surface_normal_at();

    puts("Testing SIMD sphere surface normal");
    test_sphere_surface_normal_at_x8();
}
