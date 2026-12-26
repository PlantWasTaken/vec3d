#include <rt2constants.h>
#include <stdio.h>
#include <assert.h>

#include <geometry3d/plane.h>
#include <geometry3d/intersect/plane.h>

#include <vec3d/vec3d.h>
#include <vec3d/comp.h>

/* Helpers */

static vec3dx8 pack_vec3dx8(const vec3d v[8]) {
    vec3dx8 r;

    for (int i = 0; i < 8; i++) {
        r.x[i] = v[i].x;
        r.y[i] = v[i].y;
        r.z[i] = v[i].z;
    }

    return r;
}

static void check_vec3dx8_lanes(const vec3dx8 *actual, const vec3d expected[8]) {
    vec3dx8 expected_x8 = pack_vec3dx8(expected);
    check_vec3dx8(actual, &expected_x8);
}

static void check_floatx8(const float actual[8], const float expected[8]) {
    for (int i = 0; i < 8; i++) {
        assert_near(actual[i], expected[i]);
    }
}

static void check_intx8(const int actual[8], const int expected[8]) {
    for (int i = 0; i < 8; i++) {
        if (actual[i] != expected[i]) {
            fprintf(stderr,
                "SIMD lane %d: actual=%d expected=%d\n",
                i, actual[i], expected[i]
            );
            assert(actual[i] == expected[i]);
        }
    }
}

/* Construction */

static void test_plane_from_point_normal(void) {
    puts("Testing plane3d_from_point_normal");

    vec3d point = {1.0f, 2.0f, 3.0f};
    vec3d normal = {0.0f, 0.0f, 1.0f};

    plane3d plane = plane3d_from_point_normal(point, normal);

    check_vec3d(plane.point, point);
    check_vec3d(plane.normal, normal);

    vec3d points[8] = {
        {0.0f, 0.0f, 0.0f},
        {1.0f, 0.0f, 0.0f},
        {2.0f, 0.0f, 0.0f},
        {3.0f, 0.0f, 0.0f},
        {4.0f, 0.0f, 0.0f},
        {5.0f, 0.0f, 0.0f},
        {6.0f, 0.0f, 0.0f},
        {7.0f, 0.0f, 0.0f}
    };

    vec3d normals[8] = {
        {0.0f, 0.0f, 1.0f},
        {0.0f, 1.0f, 0.0f},
        {1.0f, 0.0f, 0.0f},
        {0.0f, 0.0f, -1.0f},
        {0.0f, -1.0f, 0.0f},
        {-1.0f, 0.0f, 0.0f},
        {0.0f, 1.0f, 0.0f},
        {0.0f, 0.0f, 1.0f}
    };

    vec3dx8 point_x8 = pack_vec3dx8(points);
    vec3dx8 normal_x8 = pack_vec3dx8(normals);

    plane3dx8 result;

    plane3dx8_from_point_normal(&point_x8, &normal_x8, &result);

    check_vec3dx8_lanes(&result.point, points);
    check_vec3dx8_lanes(&result.normal, normals);
}

static void test_plane_from_points(void) {
    puts("Testing plane3d_from_points");

    vec3d a = {0.0f, 0.0f, 0.0f};
    vec3d b = {1.0f, 0.0f, 0.0f};
    vec3d c = {0.0f, 1.0f, 0.0f};

    plane3d plane = plane3d_from_points(a, b, c);

    check_vec3d(plane.point, a);
    check_vec3d(plane.normal, (vec3d){0.0f, 0.0f, 1.0f});

    vec3d a_values[8] = {
        {0.0f, 0.0f, 0.0f},
        {1.0f, 0.0f, 1.0f},
        {0.0f, 2.0f, 2.0f},
        {0.0f, 0.0f, 3.0f},
        {1.0f, 1.0f, 1.0f},
        {2.0f, 0.0f, 0.0f},
        {0.0f, 3.0f, 0.0f},
        {1.0f, 2.0f, 3.0f}
    };

    vec3d b_values[8] = {
        {1.0f, 0.0f, 0.0f},
        {2.0f, 0.0f, 1.0f},
        {1.0f, 2.0f, 2.0f},
        {1.0f, 0.0f, 3.0f},
        {2.0f, 1.0f, 1.0f},
        {3.0f, 0.0f, 0.0f},
        {1.0f, 3.0f, 0.0f},
        {2.0f, 2.0f, 3.0f}
    };

    vec3d c_values[8] = {
        {0.0f, 1.0f, 0.0f},
        {1.0f, 1.0f, 1.0f},
        {0.0f, 3.0f, 2.0f},
        {0.0f, 0.0f, 4.0f},
        {1.0f, 1.0f, 2.0f},
        {2.0f, 1.0f, 0.0f},
        {0.0f, 3.0f, 1.0f},
        {1.0f, 3.0f, 3.0f}
    };

    vec3dx8 a_x8 = pack_vec3dx8(a_values);
    vec3dx8 b_x8 = pack_vec3dx8(b_values);
    vec3dx8 c_x8 = pack_vec3dx8(c_values);

    plane3dx8 result;

    plane3dx8_from_points(&a_x8, &b_x8, &c_x8, &result);

    vec3d expected_normals[8] = {
        {0.0f,  0.0f, 1.0f},
        {0.0f,  0.0f, 1.0f},
        {0.0f,  0.0f, 1.0f},
        {0.0f, -1.0f, 0.0f},
        {0.0f, -1.0f, 0.0f},
        {0.0f,  0.0f, 1.0f},
        {0.0f, -1.0f, 0.0f},
        {0.0f,  0.0f, 1.0f}
    };

    check_vec3dx8_lanes(&result.point, a_values);
    check_vec3dx8_lanes(&result.normal, expected_normals);
}

/* Geometry */

static void test_plane_normalize(void) {
    puts("Testing plane3d_normalize");

    plane3d plane = {
        .point = {1.0f, 2.0f, 3.0f},
        .normal = {0.0f, 0.0f, 2.0f}
    };

    plane3d result = plane3d_normalize(plane);

    check_vec3d(result.point, plane.point);
    check_vec3d(result.normal, (vec3d){0.0f, 0.0f, 1.0f});

    vec3d points[8] = {
        {0.0f, 0.0f, 0.0f},
        {1.0f, 0.0f, 0.0f},
        {2.0f, 0.0f, 0.0f},
        {3.0f, 0.0f, 0.0f},
        {4.0f, 0.0f, 0.0f},
        {5.0f, 0.0f, 0.0f},
        {6.0f, 0.0f, 0.0f},
        {7.0f, 0.0f, 0.0f}
    };

    vec3d normals[8] = {
        {0.0f, 0.0f, 2.0f},
        {0.0f, 3.0f, 0.0f},
        {4.0f, 0.0f, 0.0f},
        {0.0f, 0.0f, -5.0f},
        {0.0f, -6.0f, 0.0f},
        {-7.0f, 0.0f, 0.0f},
        {0.0f, 8.0f, 0.0f},
        {0.0f, 0.0f, 9.0f}
    };

    vec3d expected_normals[8] = {
        {0.0f, 0.0f, 1.0f},
        {0.0f, 1.0f, 0.0f},
        {1.0f, 0.0f, 0.0f},
        {0.0f, 0.0f, -1.0f},
        {0.0f, -1.0f, 0.0f},
        {-1.0f, 0.0f, 0.0f},
        {0.0f, 1.0f, 0.0f},
        {0.0f, 0.0f, 1.0f}
    };

    plane3dx8 input = {
        .point = pack_vec3dx8(points),
        .normal = pack_vec3dx8(normals)
    };

    plane3dx8 output;

    plane3dx8_normalize(&input, &output);

    check_vec3dx8_lanes(&output.point, points);
    check_vec3dx8_lanes(&output.normal, expected_normals);
}

static void test_plane_flip(void) {
    puts("Testing plane3d_flip");

    plane3d plane = {
        .point = {1.0f, 2.0f, 3.0f},
        .normal = {0.0f, 0.0f, 1.0f}
    };

    plane3d result = plane3d_flip(plane);

    check_vec3d(result.point, plane.point);
    check_vec3d(result.normal, (vec3d){0.0f, 0.0f, -1.0f});

    vec3d points[8] = {
        {0.0f, 0.0f, 0.0f},
        {1.0f, 0.0f, 0.0f},
        {2.0f, 0.0f, 0.0f},
        {3.0f, 0.0f, 0.0f},
        {4.0f, 0.0f, 0.0f},
        {5.0f, 0.0f, 0.0f},
        {6.0f, 0.0f, 0.0f},
        {7.0f, 0.0f, 0.0f}
    };

    vec3d normals[8] = {
        {1.0f, 0.0f, 0.0f},
        {0.0f, 1.0f, 0.0f},
        {0.0f, 0.0f, 1.0f},
        {-1.0f, 0.0f, 0.0f},
        {0.0f, -1.0f, 0.0f},
        {0.0f, 0.0f, -1.0f},
        {1.0f, 1.0f, 0.0f},
        {0.0f, 1.0f, 1.0f}
    };

    vec3d expected_normals[8];

    for (int i = 0; i < 8; i++) {
        expected_normals[i] = (vec3d){
            -normals[i].x,
            -normals[i].y,
            -normals[i].z
        };
    }

    plane3dx8 input = {
        .point = pack_vec3dx8(points),
        .normal = pack_vec3dx8(normals)
    };

    plane3dx8 output;

    plane3dx8_flip(&input, &output);

    check_vec3dx8_lanes(&output.point, points);
    check_vec3dx8_lanes(&output.normal, expected_normals);
}

static void test_plane_signed_distance(void) {
    puts("Testing plane3d_signed_distance");

    plane3d plane = {
        .point = {0.0f, 0.0f, 0.0f},
        .normal = {0.0f, 0.0f, 1.0f}
    };

    assert_near(plane3d_signed_distance(plane, (vec3d){0.0f, 0.0f, 5.0f}), 5.0f);
    assert_near(plane3d_signed_distance(plane, (vec3d){0.0f, 0.0f, -3.0f}), -3.0f);
    assert_near(plane3d_signed_distance(plane, (vec3d){2.0f, 3.0f, 0.0f}), 0.0f);
    assert_near(plane3d_signed_distance(plane, (vec3d){1.0f, 2.0f, 1.0f}), 1.0f);

    vec3d points[8] = {
        {0.0f, 0.0f, 5.0f},
        {0.0f, 0.0f, -3.0f},
        {2.0f, 3.0f, 0.0f},
        {1.0f, 2.0f, 1.0f},
        {-1.0f, 4.0f, 2.0f},
        {5.0f, 5.0f, -2.0f},
        {0.0f, 0.0f, 0.5f},
        {10.0f, -3.0f, -4.0f}
    };

    const float expected[8] = {
        5.0f, -3.0f, 0.0f, 1.0f,
        2.0f, -2.0f, 0.5f, -4.0f
    };

    plane3dx8 plane_x8 = {
        .point = {
            .x = {0},
            .y = {0},
            .z = {0}
        },
        .normal = {
            .x = {0},
            .y = {0},
            .z = {1, 1, 1, 1, 1, 1, 1, 1}
        }
    };

    vec3dx8 points_x8 = pack_vec3dx8(points);
    float result[8];

    plane3dx8_signed_distance(&plane_x8, &points_x8, result);

    check_floatx8(result, expected);
}

static void test_plane_project_point(void) {
    puts("Testing plane3d_project_point");

    plane3d plane = {
        .point = {0.0f, 0.0f, 0.0f},
        .normal = {0.0f, 0.0f, 1.0f}
    };

    check_vec3d(
        plane3d_project_point(plane, (vec3d){1.0f, 2.0f, 5.0f}),
        (vec3d){1.0f, 2.0f, 0.0f}
    );

    check_vec3d(
        plane3d_project_point(plane, (vec3d){-3.0f, 4.0f, -2.0f}),
        (vec3d){-3.0f, 4.0f, 0.0f}
    );

    check_vec3d(
        plane3d_project_point(plane, (vec3d){1.0f, 2.0f, 0.0f}),
        (vec3d){1.0f, 2.0f, 0.0f}
    );

    vec3d points[8] = {
        {1.0f, 2.0f, 5.0f},
        {-3.0f, 4.0f, -2.0f},
        {0.0f, 0.0f, 0.0f},
        {5.0f, 6.0f, 1.0f},
        {-1.0f, -2.0f, -3.0f},
        {7.0f, 8.0f, 9.0f},
        {2.0f, 3.0f, -4.0f},
        {-5.0f, 1.0f, 2.0f}
    };

    vec3d expected[8] = {
        {1.0f, 2.0f, 0.0f},
        {-3.0f, 4.0f, 0.0f},
        {0.0f, 0.0f, 0.0f},
        {5.0f, 6.0f, 0.0f},
        {-1.0f, -2.0f, 0.0f},
        {7.0f, 8.0f, 0.0f},
        {2.0f, 3.0f, 0.0f},
        {-5.0f, 1.0f, 0.0f}
    };

    plane3dx8 plane_x8 = {
        .point = {
            .x = {0},
            .y = {0},
            .z = {0}
        },
        .normal = {
            .x = {0},
            .y = {0},
            .z = {1, 1, 1, 1, 1, 1, 1, 1}
        }
    };

    vec3dx8 points_x8 = pack_vec3dx8(points);
    vec3dx8 result;

    plane3dx8_project_point(&plane_x8, &points_x8, &result);

    check_vec3dx8_lanes(&result, expected);
}

static void test_plane_contains_point(void) {
    puts("Testing plane3d_contains_point");

    plane3d plane = {
        .point = {0.0f, 0.0f, 0.0f},
        .normal = {0.0f, 0.0f, 1.0f}
    };

    assert(plane3d_contains_point(plane, (vec3d){1.0f, 2.0f, 0.0f}) == 1);
    assert(plane3d_contains_point(plane, (vec3d){1.0f, 2.0f, 5.0f}) == 0);
    assert(plane3d_contains_point(plane, (vec3d){1.0f, 2.0f, -3.0f}) == 0);

    vec3d points[8] = {
        {1.0f, 2.0f, 0.0f},
        {1.0f, 2.0f, 5.0f},
        {1.0f, 2.0f, -3.0f},
        {0.0f, 0.0f, 0.0f},
        {-5.0f, 3.0f, 0.0f},
        {1.0f, 1.0f, 0.0001f},
        {2.0f, 3.0f, -0.0001f},
        {0.0f, 0.0f, 10.0f}
    };

    const int expected[8] = {
        1, 0, 0, 1, 1, 0, 0, 0
    };

    plane3dx8 plane_x8 = {
        .point = {
            .x = {0},
            .y = {0},
            .z = {0}
        },
        .normal = {
            .x = {0},
            .y = {0},
            .z = {1, 1, 1, 1, 1, 1, 1, 1}
        }
    };

    vec3dx8 points_x8 = pack_vec3dx8(points);
    int result[8];

    plane3dx8_contains_point(&plane_x8, &points_x8, result);

    check_intx8(result, expected);
}

/* Ray intersection */

static void test_plane_intersect_ray(void) {
    puts("Testing plane3d_intersect_ray");

    plane3d plane = {
        .point = {0.0f, 0.0f, 0.0f},
        .normal = {0.0f, 0.0f, 1.0f}
    };

    float t = -1.0f;

    assert(plane3d_intersect_ray(
        plane,
        (ray3d){
            .origin = {0.0f, 0.0f, -2.0f},
            .direction = {0.0f, 0.0f, 1.0f}
        },
        &t
    ) == 1);
    assert_near(t, 2.0f);

    assert(plane3d_intersect_ray(
        plane,
        (ray3d){
            .origin = {0.0f, 0.0f, 2.0f},
            .direction = {0.0f, 0.0f, -1.0f}
        },
        &t
    ) == 1);
    assert_near(t, 2.0f);

    /* Reject t == 0. */
    assert(plane3d_intersect_ray(
        plane,
        (ray3d){
            .origin = {0.0f, 0.0f, 0.0f},
            .direction = {0.0f, 0.0f, 1.0f}
        },
        &t
    ) == 0);
    assert_near(t, 0.0f);

    /* Reject intersections behind the ray. */
    assert(plane3d_intersect_ray(
        plane,
        (ray3d){
            .origin = {0.0f, 0.0f, 2.0f},
            .direction = {0.0f, 0.0f, 1.0f}
        },
        &t
    ) == 0);
    assert_near(t, 0.0f);

    /* Reject parallel rays. */
    assert(plane3d_intersect_ray(
        plane,
        (ray3d){
            .origin = {0.0f, 0.0f, -2.0f},
            .direction = {1.0f, 0.0f, 0.0f}
        },
        &t
    ) == 0);
    assert_near(t, 0.0f);

    /* Reject intersections closer than EPSILON. */
    assert(plane3d_intersect_ray(
        plane,
        (ray3d){
            .origin = {0.0f, 0.0f, -EPSILON * 0.5f},
            .direction = {0.0f, 0.0f, 1.0f}
        },
        &t
    ) == 0);
    assert_near(t, 0.0f);

    /* Accept intersections beyond EPSILON. */
    assert(plane3d_intersect_ray(
        plane,
        (ray3d){
            .origin = {0.0f, 0.0f, -EPSILON * 2.0f},
            .direction = {0.0f, 0.0f, 1.0f}
        },
        &t
    ) == 1);
    assert_near(t, EPSILON * 2.0f);
}

static void test_plane_intersect_ray_x8(void) {
    puts("Testing plane3dx8_intersect_ray");

    vec3d points[8] = {
        {0.0f, 0.0f, 0.0f},
        {0.0f, 0.0f, 0.0f},
        {0.0f, 0.0f, 0.0f},
        {0.0f, 0.0f, 0.0f},
        {0.0f, 0.0f, 0.0f},
        {0.0f, 0.0f, 0.0f},
        {0.0f, 0.0f, 0.0f},
        {0.0f, 0.0f, 0.0f}
    };

    vec3d normals[8] = {
        {0.0f, 0.0f, 1.0f},
        {0.0f, 0.0f, 1.0f},
        {0.0f, 0.0f, 1.0f},
        {0.0f, 0.0f, 1.0f},
        {0.0f, 0.0f, 1.0f},
        {0.0f, 0.0f, 1.0f},
        {0.0f, 0.0f, 1.0f},
        {0.0f, 0.0f, 1.0f}
    };

    vec3d origins[8] = {
        {0.0f, 0.0f, -2.0f},
        {0.0f, 0.0f, 2.0f},
        {0.0f, 0.0f, 0.0f},
        {0.0f, 0.0f, -2.0f},
        {0.0f, 0.0f, 2.0f},
        {0.0f, 0.0f, -EPSILON * 0.5f},
        {0.0f, 0.0f, -EPSILON * 2.0f},
        {0.0f, 0.0f, -1.0f}
    };

    vec3d directions[8] = {
        {0.0f, 0.0f, 1.0f},
        {0.0f, 0.0f, -1.0f},
        {0.0f, 0.0f, 1.0f},
        {1.0f, 0.0f, 0.0f},
        {0.0f, 0.0f, 1.0f},
        {0.0f, 0.0f, 1.0f},
        {0.0f, 0.0f, 1.0f},
        {0.0f, 0.0f, 1.0f}
    };

    const int expected_hit[8] = {
        1, 1, 0, 0, 0, 0, 1, 1
    };

    const float expected_t[8] = {
        2.0f, 2.0f, 0.0f, 0.0f,
        0.0f, 0.0f, EPSILON * 2.0f, 1.0f
    };

    plane3dx8 plane = {
        .point = pack_vec3dx8(points),
        .normal = pack_vec3dx8(normals)
    };

    ray3dx8 ray = {
        .origin = pack_vec3dx8(origins),
        .direction = pack_vec3dx8(directions)
    };

    int hit[8];
    float t[8];

    plane3dx8_intersect_ray(&plane, &ray, hit, t);

    check_intx8(hit, expected_hit);
    check_floatx8(t, expected_t);
}

/* Test runner */

void test_geometry3d_plane(void);

void test_geometry3d_plane(void) {
    puts("Running test_plane_from_point_normal...");
    test_plane_from_point_normal();

    puts("Running test_plane_from_points...");
    test_plane_from_points();

    puts("Running test_plane_normalize...");
    test_plane_normalize();

    puts("Running test_plane_flip...");
    test_plane_flip();

    puts("Running test_plane_signed_distance...");
    test_plane_signed_distance();

    puts("Running test_plane_project_point...");
    test_plane_project_point();

    puts("Running test_plane_contains_point...");
    test_plane_contains_point();

    puts("Running test_plane_intersect_ray...");
    test_plane_intersect_ray();

    puts("Running test_plane_intersect_ray_x8...");
    test_plane_intersect_ray_x8();
}
