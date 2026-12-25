#include <math.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>

#include <ray3d/arithmetic.h>
#include <rt2constants.h>
#include <vec3d/comp.h>

/* Scalar and SIMD differential testing. */

static ray3d get_ray_lane(const ray3dx8 *ray, int i)
{
    return (ray3d){
        {ray->origin.x[i], ray->origin.y[i], ray->origin.z[i]},
        {ray->direction.x[i], ray->direction.y[i], ray->direction.z[i]}
    };
}

static vec3d get_vec3dx8_lane(const vec3dx8 *v, int i)
{
    return (vec3d){v->x[i], v->y[i], v->z[i]};
}

static void set_vec3dx8_lane(vec3dx8 *v, int i, vec3d value)
{
    v->x[i] = value.x;
    v->y[i] = value.y;
    v->z[i] = value.z;
}

static void check_ray3d(ray3d actual, ray3d expected)
{
    check_vec3d(actual.origin, expected.origin);
    check_vec3d(actual.direction, expected.direction);
}

static void check_ray3dx8(const ray3dx8 *actual, const ray3dx8 *expected)
{
    check_vec3dx8(&actual->origin, &expected->origin);
    check_vec3dx8(&actual->direction, &expected->direction);
}

static void test_at(void)
{
    const ray3d ray = {
        {1.0f, 2.0f, 3.0f},
        {2.0f, 3.0f, 4.0f}
    };

    check_vec3d(ray3d_at(ray, 2.0f), (vec3d){5.0f, 8.0f, 11.0f});
    check_vec3d(ray3d_at(ray, -1.0f), (vec3d){-1.0f, -1.0f, -1.0f});

    const ray3dx8 rv = {
        /* origin */
        {
            {1, 2, 3, 4, 5, 6, 7, 8},
            {2, 3, 4, 5, 6, 7, 8, 9},
            {3, 4, 5, 6, 7, 8, 9, 10}
        },
        /* direction */
        {
            {2, 2, 2, 2, 2, 2, 2, 2},
            {3, 3, 3, 3, 3, 3, 3, 3},
            {4, 4, 4, 4, 4, 4, 4, 4}
        }
    };

    vec3dx8 r;
    vec3dx8 expected;

    for (int i = 0; i < 8; ++i) {
        expected.x[i] = rv.origin.x[i] + rv.direction.x[i] * 2.0f;
        expected.y[i] = rv.origin.y[i] + rv.direction.y[i] * 2.0f;
        expected.z[i] = rv.origin.z[i] + rv.direction.z[i] * 2.0f;
    }

    float sc[8] = {
        2.0f, 2.0f, 2.0f, 2.0f,
        2.0f, 2.0f, 2.0f, 2.0f
    };

    ray3dx8_at(&rv, sc, &r);
    check_vec3dx8(&r, &expected);
}

static void test_translate(void)
{
    const ray3d ray = {
        {1.0f, 2.0f, 3.0f},
        {4.0f, 5.0f, 6.0f}
    };

    check_ray3d(
        ray3d_translate(ray, (vec3d){10.0f, -2.0f, 3.0f}),
        (ray3d){{11.0f, 0.0f, 6.0f}, {4.0f, 5.0f, 6.0f}}
    );

    const ray3dx8 rv = {
        /* origin */
        {
            {1, 2, 3, 4, 5, 6, 7, 8},
            {2, 3, 4, 5, 6, 7, 8, 9},
            {3, 4, 5, 6, 7, 8, 9, 10}
        },
        /* direction */
        {
            {4, 4, 4, 4, 4, 4, 4, 4},
            {5, 5, 5, 5, 5, 5, 5, 5},
            {6, 6, 6, 6, 6, 6, 6, 6}
        }
    };

    const vec3dx8 offset = {
        {10, 20, 30, 40, 50, 60, 70, 80},
        {-1, -2, -3, -4, -5, -6, -7, -8},
        {5, 6, 7, 8, 9, 10, 11, 12}
    };

    ray3dx8 r;
    ray3dx8 expected;

    for (int i = 0; i < 8; ++i) {
        ray3d e = ray3d_translate(get_ray_lane(&rv, i), get_vec3dx8_lane(&offset, i));
        set_vec3dx8_lane(&expected.origin, i, e.origin);
        set_vec3dx8_lane(&expected.direction, i, e.direction);
    }

    ray3dx8_translate(&rv, &offset, &r);
    check_ray3dx8(&r, &expected);
}

static void test_norm(void)
{
    const ray3d ray = {
        {1.0f, 2.0f, 3.0f},
        {0.0f, 3.0f, 4.0f}
    };

    check_ray3d(
        ray3d_norm(ray),
        (ray3d){{1.0f, 2.0f, 3.0f}, {0.0f, 0.6f, 0.8f}}
    );

    const ray3dx8 rv = {
        /* origin */
        {
            {1, 2, 3, 4, 5, 6, 7, 8},
            {2, 3, 4, 5, 6, 7, 8, 9},
            {3, 4, 5, 6, 7, 8, 9, 10}
        },
        /* direction */
        {
            {0, 0, 0, 0, 0, 0, 0, 0},
            {3, 3, 3, 3, 3, 3, 3, 3},
            {4, 4, 4, 4, 4, 4, 4, 4}
        }
    };

    ray3dx8 r;
    ray3dx8 expected;

    for (int i = 0; i < 8; ++i) {
        ray3d e = ray3d_norm(get_ray_lane(&rv, i));
        set_vec3dx8_lane(&expected.origin, i, e.origin);
        set_vec3dx8_lane(&expected.direction, i, e.direction);
    }

    ray3dx8_norm(&rv, &r);
    check_ray3dx8(&r, &expected);
}

static void test_reflect(void)
{
    const ray3d ray = {
        {1.0f, 2.0f, 3.0f},
        {1.0f, -1.0f, 0.0f}
    };
    const vec3d normal = {0.0f, 2.0f, 0.0f};

    check_ray3d(
        ray3d_reflect(ray, normal),
        (ray3d){{1.0f, 2.0f, 3.0f}, {1.0f, 1.0f, 0.0f}}
    );

    const ray3dx8 rv = {
        /* origin */
        {
            {1, 2, 3, 4, 5, 6, 7, 8},
            {1, 1, 1, 1, 1, 1, 1, 1},
            {-1, -2, -3, -4, -5, -6, -7, -8}
        },
        /* direction */
        {
            {1, 1, 1, 1, 1, 1, 1, 1},
            {-1, -1, -1, -1, -1, -1, -1, -1},
            {0, 0, 0, 0, 0, 0, 0, 0}
        }
    };

    const vec3dx8 nv = {
        {0, 0, 0, 0, 0, 0, 0, 0},
        {1, 1, 1, 1, 1, 1, 1, 1},
        {0, 0, 0, 0, 0, 0, 0, 0}
    };

    ray3dx8 r;
    ray3dx8 expected;

    for (int i = 0; i < 8; ++i) {
        ray3d e = ray3d_reflect(get_ray_lane(&rv, i), get_vec3dx8_lane(&nv, i));
        set_vec3dx8_lane(&expected.origin, i, e.origin);
        set_vec3dx8_lane(&expected.direction, i, e.direction);
    }

    ray3dx8_reflect(&rv, &nv, &r);
    check_ray3dx8(&r, &expected);
}

static void test_reflect_norm(void)
{
    const ray3d ray = {
        {1.0f, 2.0f, 3.0f},
        {1.0f, -1.0f, 0.0f}
    };
    const vec3d normal = {0.0f, 1.0f, 0.0f};

    check_ray3d(
        ray3d_reflect_norm(ray, normal),
        (ray3d){{1.0f, 2.0f, 3.0f}, {1.0f, 1.0f, 0.0f}}
    );

    const ray3dx8 rv = {
        /* origin */
        {
            {1, 2, 3, 4, 5, 6, 7, 8},
            {1, 1, 1, 1, 1, 1, 1, 1},
            {-1, -2, -3, -4, -5, -6, -7, -8}
        },
        /* direction */
        {
            {0.70710678f, 0.70710678f, 0.70710678f, 0.70710678f,
             0.70710678f, 0.70710678f, 0.70710678f, 0.70710678f},
            {-0.70710678f, -0.70710678f, -0.70710678f, -0.70710678f,
             -0.70710678f, -0.70710678f, -0.70710678f, -0.70710678f},
            {0, 0, 0, 0, 0, 0, 0, 0}
        }
    };

    const vec3dx8 nv = {
        {0, 0, 0, 0, 0, 0, 0, 0},
        {1, 1, 1, 1, 1, 1, 1, 1},
        {0, 0, 0, 0, 0, 0, 0, 0}
    };

    ray3dx8 r;
    ray3dx8 expected;

    for (int i = 0; i < 8; ++i) {
        ray3d e = ray3d_reflect_norm(get_ray_lane(&rv, i), get_vec3dx8_lane(&nv, i));
        set_vec3dx8_lane(&expected.origin, i, e.origin);
        set_vec3dx8_lane(&expected.direction, i, e.direction);
    }

    ray3dx8_reflect_norm(&rv, &nv, &r);
    check_ray3dx8(&r, &expected);
}

static void test_refract_norm(void)
{
    const ray3d ray = {
        {1.0f, 2.0f, 3.0f},
        {0.6f, -0.8f, 0.0f}
    };
    const vec3d normal = {0.0f, 1.0f, 0.0f};

    check_ray3d(
        ray3d_refract_norm(ray, normal, 0.5f),
        (ray3d){{1.0f, 2.0f, 3.0f}, {0.3f, -0.9539392f, 0.0f}}
    );

    /* Total internal reflection. */
    const ray3d tir_ray = {
        {0.0f, 0.0f, 0.0f},
        {0.9f, 0.4358899f, 0.0f}
    };
    const vec3d tir_normal = {0.0f, -1.0f, 0.0f};

    check_ray3d(
        ray3d_refract_norm(tir_ray, tir_normal, 2.0f),
        (ray3d){{0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}}
    );

    const ray3dx8 rv = {
        /* origin */
        {
            {1, 2, 3, 4, 5, 6, 7, 8},
            {2, 2, 2, 2, 2, 2, 2, 2},
            {3, 3, 3, 3, 3, 3, 3, 3}
        },
        /* direction */
        {
            {0.6f, 0.6f, 0.6f, 0.6f, 0.6f, 0.6f, 0.6f, 0.6f},
            {-0.8f, -0.8f, -0.8f, -0.8f, -0.8f, -0.8f, -0.8f, -0.8f},
            {0, 0, 0, 0, 0, 0, 0, 0}
        }
    };

    const vec3dx8 nv = {
        {0, 0, 0, 0, 0, 0, 0, 0},
        {1, 1, 1, 1, 1, 1, 1, 1},
        {0, 0, 0, 0, 0, 0, 0, 0}
    };

    ray3dx8 r;
    ray3dx8 expected;

    for (int i = 0; i < 8; ++i) {
        ray3d e = ray3d_refract_norm(
            get_ray_lane(&rv, i),
            get_vec3dx8_lane(&nv, i),
            0.5f
        );
        set_vec3dx8_lane(&expected.origin, i, e.origin);
        set_vec3dx8_lane(&expected.direction, i, e.direction);
    }

    ray3dx8_refract_norm(&rv, &nv, 0.5f, &r);
    check_ray3dx8(&r, &expected);
}

static void test_dist_sq(void)
{
    const ray3d ray = {
        {0.0f, 0.0f, 0.0f},
        {2.0f, 0.0f, 0.0f}
    };

    assert_near(ray3d_dist_sq(ray, (vec3d){4.0f, 3.0f, 0.0f}), 9.0f);
    assert_near(ray3d_dist_sq(ray, (vec3d){-2.0f, 3.0f, 0.0f}), 13.0f);
    assert_near(ray3d_dist_sq(ray, (vec3d){4.0f, 0.0f, 0.0f}), 0.0f);

    const ray3dx8 ray_input = {
        /* origin */
        {
            {0, 0, 0, 0, 0, 0, 0, 0},
            {0, 0, 0, 0, 0, 0, 0, 0},
            {0, 0, 0, 0, 0, 0, 0, 0}
        },
        /* direction */
        {
            {2, 2, 2, 2, 2, 2, 2, 2},
            {0, 0, 0, 0, 0, 0, 0, 0},
            {0, 0, 0, 0, 0, 0, 0, 0}
        }
    };

    const vec3dx8 points = {
        {4, -2, 4, 2, 6, -3, 0, 8},
        {3, 3, 0, 4, 0, 4, 0, 2},
        {0, 0, 0, 0, 8, 0, 5, 0}
    };

    float r[8];
    float expected[8];

    for (int i = 0; i < 8; ++i) {
        expected[i] = ray3d_dist_sq(get_ray_lane(&ray_input, i), get_vec3dx8_lane(&points, i));
    }

    ray3dx8_dist_sq(&ray_input, &points, r);

    for (int i = 0; i < 8; ++i) {
        assert_near(r[i], expected[i]);
    }
}

static void test_dist(void)
{
    const ray3d ray = {
        {0.0f, 0.0f, 0.0f},
        {2.0f, 0.0f, 0.0f}
    };

    assert_near(ray3d_dist(ray, (vec3d){4.0f, 3.0f, 0.0f}), 3.0f);
    assert_near(ray3d_dist(ray, (vec3d){-2.0f, 3.0f, 0.0f}), sqrtf(13.0f));

    const ray3dx8 ray_input = {
        /* origin */
        {
            {0, 0, 0, 0, 0, 0, 0, 0},
            {0, 0, 0, 0, 0, 0, 0, 0},
            {0, 0, 0, 0, 0, 0, 0, 0}
        },
        /* direction */
        {
            {2, 2, 2, 2, 2, 2, 2, 2},
            {0, 0, 0, 0, 0, 0, 0, 0},
            {0, 0, 0, 0, 0, 0, 0, 0}
        }
    };

    const vec3dx8 points = {
        {4, -2, 4, 2, 6, -3, 0, 8},
        {3, 3, 0, 4, 0, 4, 0, 2},
        {0, 0, 0, 0, 8, 0, 5, 0}
    };

    float r[8];
    float expected[8];

    for (int i = 0; i < 8; ++i) {
        expected[i] = ray3d_dist(get_ray_lane(&ray_input, i), get_vec3dx8_lane(&points, i));
    }

    ray3dx8_dist(&ray_input, &points, r);

    for (int i = 0; i < 8; ++i) {
        assert_near(r[i], expected[i]);
    }
}

static void test_is_valid(void)
{
    const ray3d valid_ray = {
        {1.0f, 2.0f, 3.0f},
        {0.0f, 1.0f, 0.0f}
    };
    const ray3d zero_direction = {
        {0.0f, 0.0f, 0.0f},
        {0.0f, 0.0f, 0.0f}
    };
    const ray3d nan_origin = {
        {NAN, 0.0f, 0.0f},
        {1.0f, 0.0f, 0.0f}
    };
    const ray3d infinite_direction = {
        {0.0f, 0.0f, 0.0f},
        {INFINITY, 1.0f, 0.0f}
    };

    if (!ray3d_is_valid(valid_ray)) {
        assert_near(0.0f, 1.0f);
    }
    if (ray3d_is_valid(zero_direction)) {
        assert_near(0.0f, 1.0f);
    }
    if (ray3d_is_valid(nan_origin)) {
        assert_near(0.0f, 1.0f);
    }
    if (ray3d_is_valid(infinite_direction)) {
        assert_near(0.0f, 1.0f);
    }

    const ray3dx8 input = {
        /* origin */
        {
            {0, 0, 0, 0, NAN, 0, 0, 0},
            {0, 0, 0, 0, 0, INFINITY, 0, 0},
            {0, 0, 0, 0, 0, 0, -INFINITY, 0}
        },
        /* direction */
        {
            {1, 0, 1, 1, 1, 1, 1, 1},
            {0, 0, 0, 0, 0, 0, 0, 0},
            {0, 0, 0, 0, 0, 0, 0, 0}
        }
    };

    uint32_t r[8];

    ray3dx8_is_valid(&input, r);

    for (int i = 0; i < 8; ++i) {
        uint32_t expected = ray3d_is_valid(get_ray_lane(&input, i)) ? 1u : 0u;
        if (r[i] != expected) {
            assert_near((float)r[i], (float)expected);
        }
    }
}

static void test_contains_point(void)
{
    const ray3d ray = {
        {0.0f, 0.0f, 0.0f},
        {1.0f, 0.0f, 0.0f}
    };

    if (!ray3d_contains_point(ray, (vec3d){5.0f, 0.0f, 0.0f})) {
        assert_near(0.0f, 1.0f);
    }
    if (ray3d_contains_point(ray, (vec3d){5.0f, 1.0f, 0.0f})) {
        assert_near(0.0f, 1.0f);
    }
    if (ray3d_contains_point(ray, (vec3d){-5.0f, 0.0f, 0.0f})) {
        assert_near(0.0f, 1.0f);
    }

    const ray3dx8 input = {
        /* origin */
        {
            {0, 0, 0, 0, 0, 0, 0, 0},
            {0, 0, 0, 0, 0, 0, 0, 0},
            {0, 0, 0, 0, 0, 0, 0, 0}
        },
        /* direction */
        {
            {1, 1, 1, 1, 1, 1, 1, 1},
            {0, 0, 0, 0, 0, 0, 0, 0},
            {0, 0, 0, 0, 0, 0, 0, 0}
        }
    };

    const vec3dx8 points = {
        {1, 2, 3, 4, 5, 6, 7, -1},
        {0, 0, 1, 0, 0, 1, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0}
    };

    uint32_t r[8];

    ray3dx8_contains_point(&input, &points, r);

    for (int i = 0; i < 8; ++i) {
        uint32_t expected = ray3d_contains_point(
            get_ray_lane(&input, i),
            get_vec3dx8_lane(&points, i)
        ) ? 1u : 0u;

        if (r[i] != expected) {
            assert_near((float)r[i], (float)expected);
        }
    }
}

void test_ray3d_arithmetic(void);

void test_ray3d_arithmetic(void)
{
    puts("Testing ray at");
    test_at();

    puts("Testing ray translate");
    test_translate();

    puts("Testing ray norm");
    test_norm();

    puts("Testing ray reflect");
    test_reflect();

    puts("Testing ray reflect norm");
    test_reflect_norm();

    puts("Testing ray refract norm");
    test_refract_norm();

    puts("Testing ray distance squared");
    test_dist_sq();

    puts("Testing ray distance");
    test_dist();

    puts("Testing ray validity");
    test_is_valid();

    puts("Testing ray point containment");
    test_contains_point();
}
