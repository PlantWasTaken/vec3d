
#include <math.h>
#include <vec3d/arithmetic.h>
#include <rt2constants.h>
#include <vec3d/comp.h>
#include <stdio.h>

/* Scalar and SIMD differential testing. */

static void test_add(void)
{
    const vec3d a = {2.0f, -4.0f, 6.0f};
    const vec3d b = {4.0f, 2.0f, -3.0f};

    check_vec3d(vec3d_add(a, b), (vec3d){6.0f, -2.0f, 3.0f});

    const vec3dx8 av = {
        {1, 2, 3, 4, 5, 6, 7, 8},
        {-1, -2, -3, -4, -5, -6, -7, -8},
        {2, 4, 6, 8, 10, 12, 14, 16}
    };

    const vec3dx8 bv = {
        {2, 3, 4, 5, 6, 7, 8, 9},
        {1, 2, 3, 4, 5, 6, 7, 8},
        {1, 2, 3, 4, 5, 6, 7, 8}
    };

    vec3dx8 r;
    vec3dx8 expected;

    for (int i = 0; i < 8; ++i) {
        expected.x[i] = av.x[i] + bv.x[i];
        expected.y[i] = av.y[i] + bv.y[i];
        expected.z[i] = av.z[i] + bv.z[i];
    }

    vec3dx8_add(&av, &bv, &r);
    check_vec3dx8(&r, &expected);
}

static void test_sub(void)
{
    const vec3d a = {2.0f, -4.0f, 6.0f};
    const vec3d b = {4.0f, 2.0f, -3.0f};

    check_vec3d(vec3d_sub(a, b), (vec3d){-2.0f, -6.0f, 9.0f});

    const vec3dx8 av = {
        {1, 2, 3, 4, 5, 6, 7, 8},
        {-1, -2, -3, -4, -5, -6, -7, -8},
        {2, 4, 6, 8, 10, 12, 14, 16}
    };

    const vec3dx8 bv = {
        {2, 3, 4, 5, 6, 7, 8, 9},
        {1, 2, 3, 4, 5, 6, 7, 8},
        {1, 2, 3, 4, 5, 6, 7, 8}
    };

    vec3dx8 r;
    vec3dx8 expected;

    for (int i = 0; i < 8; ++i) {
        expected.x[i] = av.x[i] - bv.x[i];
        expected.y[i] = av.y[i] - bv.y[i];
        expected.z[i] = av.z[i] - bv.z[i];
    }

    vec3dx8_sub(&av, &bv, &r);
    check_vec3dx8(&r, &expected);
}

static void test_mul(void)
{
    const vec3d a = {2.0f, -4.0f, 6.0f};
    const vec3d b = {4.0f, 2.0f, -3.0f};

    check_vec3d(vec3d_mul(a, b), (vec3d){8.0f, -8.0f, -18.0f});

    const vec3dx8 av = {
        {1, 2, 3, 4, 5, 6, 7, 8},
        {-1, -2, -3, -4, -5, -6, -7, -8},
        {2, 4, 6, 8, 10, 12, 14, 16}
    };

    const vec3dx8 bv = {
        {2, 3, 4, 5, 6, 7, 8, 9},
        {1, 2, 3, 4, 5, 6, 7, 8},
        {1, 2, 3, 4, 5, 6, 7, 8}
    };

    vec3dx8 r;
    vec3dx8 expected;

    for (int i = 0; i < 8; ++i) {
        expected.x[i] = av.x[i] * bv.x[i];
        expected.y[i] = av.y[i] * bv.y[i];
        expected.z[i] = av.z[i] * bv.z[i];
    }

    vec3dx8_mul(&av, &bv, &r);
    check_vec3dx8(&r, &expected);
}

static void test_div(void)
{
    const vec3d a = {2.0f, -4.0f, 6.0f};
    const vec3d b = {4.0f, 2.0f, -3.0f};

    check_vec3d(vec3d_div(a, b), (vec3d){0.5f, -2.0f, -2.0f});

    const vec3dx8 av = {
        {2, 4, 6, 8, 10, 12, 14, 16},
        {-2, -4, -6, -8, -10, -12, -14, -16},
        {3, 6, 9, 12, 15, 18, 21, 24}
    };

    const vec3dx8 bv = {
        {2, 2, 2, 2, 2, 2, 2, 2},
        {2, 2, 2, 2, 2, 2, 2, 2},
        {3, 3, 3, 3, 3, 3, 3, 3}
    };

    vec3dx8 r;
    vec3dx8 expected;

    for (int i = 0; i < 8; ++i) {
        expected.x[i] = av.x[i] / bv.x[i];
        expected.y[i] = av.y[i] / bv.y[i];
        expected.z[i] = av.z[i] / bv.z[i];
    }

    vec3dx8_div(&av, &bv, &r);
    check_vec3dx8(&r, &expected);
}

static void test_scale(void)
{
    const vec3d v = {2.0f, -4.0f, 6.0f};

    check_vec3d(vec3d_scale(v, 5.0f),
                (vec3d){10.0f, -20.0f, 30.0f});

    const vec3dx8 av = {
        {1, 2, 3, 4, 5, 6, 7, 8},
        {-1, -2, -3, -4, -5, -6, -7, -8},
        {2, 4, 6, 8, 10, 12, 14, 16}
    };

    vec3dx8 r;
    vec3dx8 expected;

    for (int i = 0; i < 8; ++i) {
        expected.x[i] = av.x[i] * 5.0f;
        expected.y[i] = av.y[i] * 5.0f;
        expected.z[i] = av.z[i] * 5.0f;
    }

    float sc[8] = {
        5.0f, 5.0f, 5.0f, 5.0f,
        5.0f, 5.0f, 5.0f, 5.0f
    };

    vec3dx8_scale(&av, sc, &r);
    check_vec3dx8(&r, &expected);
}

static void test_neg(void)
{
    const vec3d v = {2.0f, -4.0f, 6.0f};

    check_vec3d(vec3d_neg(v), (vec3d){-2.0f, 4.0f, -6.0f});

    const vec3dx8 av = {
        {1, 2, 3, 4, 5, 6, 7, 8},
        {-1, -2, -3, -4, -5, -6, -7, -8},
        {2, 4, 6, 8, 10, 12, 14, 16}
    };

    vec3dx8 r;
    vec3dx8 expected;

    for (int i = 0; i < 8; ++i) {
        expected.x[i] = -av.x[i];
        expected.y[i] = -av.y[i];
        expected.z[i] = -av.z[i];
    }

    vec3dx8_neg(&av, &r);
    check_vec3dx8(&r, &expected);
}

static void test_abs(void)
{
    const vec3d v = {-2.0f, 4.0f, -6.0f};

    check_vec3d(vec3d_abs(v), (vec3d){2.0f, 4.0f, 6.0f});

    const vec3dx8 av = {
        {-1, -2, -3, -4, -5, -6, -7, -8},
        {1, -2, 3, -4, 5, -6, 7, -8},
        {-2, 4, -6, 8, -10, 12, -14, 16}
    };

    vec3dx8 r;
    vec3dx8 expected;

    for (int i = 0; i < 8; ++i) {
        expected.x[i] = fabsf(av.x[i]);
        expected.y[i] = fabsf(av.y[i]);
        expected.z[i] = fabsf(av.z[i]);
    }

    vec3dx8_abs(&av, &r);
    check_vec3dx8(&r, &expected);
}

static void test_min(void)
{
    const vec3d a = {2.0f, -4.0f, 6.0f};
    const vec3d b = {4.0f, 2.0f, -3.0f};

    check_vec3d(vec3d_min(a, b), (vec3d){2.0f, -4.0f, -3.0f});

    const vec3dx8 av = {
        {1, 2, 3, 4, 5, 6, 7, 8},
        {-1, -2, -3, -4, -5, -6, -7, -8},
        {2, 4, 6, 8, 10, 12, 14, 16}
    };

    const vec3dx8 bv = {
        {2, 3, 4, 5, 6, 7, 8, 9},
        {1, 2, 3, 4, 5, 6, 7, 8},
        {1, 2, 3, 4, 5, 6, 7, 8}
    };

    vec3dx8 r;
    vec3dx8 expected;

    for (int i = 0; i < 8; ++i) {
        expected.x[i] = fminf(av.x[i], bv.x[i]);
        expected.y[i] = fminf(av.y[i], bv.y[i]);
        expected.z[i] = fminf(av.z[i], bv.z[i]);
    }

    vec3dx8_min(&av, &bv, &r);
    check_vec3dx8(&r, &expected);
}

static void test_max(void)
{
    const vec3d a = {2.0f, -4.0f, 6.0f};
    const vec3d b = {4.0f, 2.0f, -3.0f};

    check_vec3d(vec3d_max(a, b), (vec3d){4.0f, 2.0f, 6.0f});

    const vec3dx8 av = {
        {1, 2, 3, 4, 5, 6, 7, 8},
        {-1, -2, -3, -4, -5, -6, -7, -8},
        {2, 4, 6, 8, 10, 12, 14, 16}
    };

    const vec3dx8 bv = {
        {2, 3, 4, 5, 6, 7, 8, 9},
        {1, 2, 3, 4, 5, 6, 7, 8},
        {1, 2, 3, 4, 5, 6, 7, 8}
    };

    vec3dx8 r;
    vec3dx8 expected;

    for (int i = 0; i < 8; ++i) {
        expected.x[i] = fmaxf(av.x[i], bv.x[i]);
        expected.y[i] = fmaxf(av.y[i], bv.y[i]);
        expected.z[i] = fmaxf(av.z[i], bv.z[i]);
    }

    vec3dx8_max(&av, &bv, &r);
    check_vec3dx8(&r, &expected);
}

static void test_clamp(void)
{
    const vec3d v = {2.0f, -4.0f, 6.0f};

    check_vec3d(vec3d_clamp(v, -1.0f, 3.0f),
                (vec3d){2.0f, -1.0f, 3.0f});

    const vec3dx8 av = {
        {-4, -3, -2, -1, 0, 1, 2, 4},
        {4, 3, 2, 1, 0, -1, -2, -4},
        {-5, -3, -1, 0, 1, 3, 5, 7}
    };

    vec3dx8 r;
    vec3dx8 expected;

    for (int i = 0; i < 8; ++i) {
        expected.x[i] = fmaxf(-1.0f, fminf(av.x[i], 3.0f));
        expected.y[i] = fmaxf(-1.0f, fminf(av.y[i], 3.0f));
        expected.z[i] = fmaxf(-1.0f, fminf(av.z[i], 3.0f));
    }

    vec3dx8_clamp(&av, -1.0f, 3.0f, &r);
    check_vec3dx8(&r, &expected);
}

static void test_angle(void)
{
    const float tolerance = 0.001f;

    /* Scalar tests */

    assert_near(
        vec3d_angle(
            (vec3d){1.0f, 0.0f, 0.0f},
            (vec3d){1.0f, 0.0f, 0.0f}
        ),
        0.0f
    );

    assert_near(
        vec3d_angle(
            (vec3d){1.0f, 0.0f, 0.0f},
            (vec3d){-1.0f, 0.0f, 0.0f}
        ),
        PI
    );

    assert_near(
        vec3d_angle(
            (vec3d){1.0f, 0.0f, 0.0f},
            (vec3d){0.0f, 1.0f, 0.0f}
        ),
        PI * 0.5f
    );

    assert_near(
        vec3d_angle(
            (vec3d){1.0f, 0.0f, 0.0f},
            (vec3d){1.0f, 1.0f, 0.0f}
        ),
        45.0f * DEG_TO_RAD
    );

    assert_near(
        vec3d_angle(
            (vec3d){1.0f, 0.0f, 0.0f},
            (vec3d){1.0f, 1.7320508f, 0.0f}
        ),
        60.0f * DEG_TO_RAD
    );

    assert_near(
        vec3d_angle(
            (vec3d){1.0f, 0.0f, 0.0f},
            (vec3d){-0.5f, 0.8660254f, 0.0f}
        ),
        120.0f * DEG_TO_RAD
    );

    assert_near(
        vec3d_angle(
            (vec3d){5.0f, 0.0f, 0.0f},
            (vec3d){0.0f, 10.0f, 0.0f}
        ),
        PI * 0.5f
    );

    assert_near(
        vec3d_angle(
            (vec3d){1.0f, 2.0f, 3.0f},
            (vec3d){4.0f, 5.0f, 6.0f}
        ),
        acosf(32.0f / (sqrtf(14.0f) * sqrtf(77.0f)))
    );

    /* Zero-length inputs */

    assert_near(
        vec3d_angle(
            (vec3d){0.0f, 0.0f, 0.0f},
            (vec3d){1.0f, 0.0f, 0.0f}
        ),
        0.0f
    );

    assert_near(
        vec3d_angle(
            (vec3d){0.0f, 0.0f, 0.0f},
            (vec3d){0.0f, 0.0f, 0.0f}
        ),
        0.0f
    );

    /* Symmetry */

    const vec3d sa = {2.0f, 3.0f, 4.0f};
    const vec3d sb = {-1.0f, 5.0f, 2.0f};

    assert_near(
        vec3d_angle(sa, sb),
        vec3d_angle(sb, sa)
    );

    /* SIMD tests */

    const vec3dx8 a = {
        {1, 1, 1, 1, 5, 0, 1, 1},
        {0, 0, 0, 0, 0, 0, 1, 2},
        {0, 0, 0, 0, 0, 0, 0, 3}
    };

    const vec3dx8 b = {
        {1, -1, 0, 1, 0, 1, 4, -1},
        {0, 0, 1, 1, 10, 0, 5, 5},
        {0, 0, 0, 0, 0, 0, 6, 2}
    };

    const float expected[8] = {
        0.0f,
        PI,
        PI * 0.5f,
        45.0f * DEG_TO_RAD,
        PI * 0.5f,
        0.0f,
        acosf(30.0f / (sqrtf(2.0f) * sqrtf(77.0f))),
        acosf(21.0f / (sqrtf(14.0f) * sqrtf(30.0f)))
    };

    float result[8];

    vec3dx8_angle(&a, &b, result);

    for (int i = 0; i < 8; ++i) {
        if (fabsf(result[i] - expected[i]) > tolerance) {
            printf(
                "SIMD angle lane %d failed: expected %f, got %f\n",
                i,
                (double)expected[i],
                (double)result[i]
            );
            assert_near(result[i], expected[i]);
        }
    }

    /* SIMD versus scalar differential test */

    for (int i = 0; i < 8; ++i) {
        const vec3d va = {a.x[i], a.y[i], a.z[i]};
        const vec3d vb = {b.x[i], b.y[i], b.z[i]};

        const float scalar = vec3d_angle(va, vb);

        assert_near(result[i], scalar);
    }
}

void test_arithmetic(void);

void test_arithmetic(void)
{
    puts("Testing add");
    test_add();

    puts("Testing sub");
    test_sub();

    puts("Testing mul");
    test_mul();

    puts("Testing div");
    test_div();

    puts("Testing scale");
    test_scale();

    puts("Testing neg");
    test_neg();

    puts("Testing abs");
    test_abs();

    puts("Testing min");
    test_min();

    puts("Testing max");
    test_max();

    puts("Testing clamp");
    test_clamp();

    puts("Testing angle ");
    test_angle();
}