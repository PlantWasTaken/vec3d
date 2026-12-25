#include <math.h>
#include <vec3d/vector.h>
#include <vec3d/comp.h>
#include <stdio.h>

/* Scalar and SIMD differential testing. */

static void test_sum(void)
{
    const vec3d v = {2.0f, -4.0f, 6.0f};
    assert_near(vec3d_sum(v), 4.0f);

    const vec3dx8 av = {
        {1, 2, 3, 4, 5, 6, 7, 8},
        {-1, -2, -3, -4, -5, -6, -7, -8},
        {2, 4, 6, 8, 10, 12, 14, 16}
    };

    float r[8];
    float expected[8];

    for (int i = 0; i < 8; ++i) {
        expected[i] = av.x[i] + av.y[i] + av.z[i];
    }

    vec3dx8_sum(&av, r);

    for (int i = 0; i < 8; ++i) {
        assert_near(r[i], expected[i]);
    }
}

static void test_dot(void)
{
    const vec3d a = {2.0f, -4.0f, 6.0f};
    const vec3d b = {4.0f, 2.0f, -3.0f};

    assert_near(vec3d_dot(a, b), -18.0f);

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

    float r[8];
    float expected[8];

    for (int i = 0; i < 8; ++i) {
        expected[i] =
            av.x[i] * bv.x[i] +
            av.y[i] * bv.y[i] +
            av.z[i] * bv.z[i];
    }

    vec3dx8_dot(&av, &bv, r);

    for (int i = 0; i < 8; ++i) {
        assert_near(r[i], expected[i]);
    }
}

static void test_cross(void)
{
    const vec3d a = {1.0f, 2.0f, 3.0f};
    const vec3d b = {4.0f, 5.0f, 6.0f};

    check_vec3d(vec3d_cross(a, b), (vec3d){-3.0f, 6.0f, -3.0f});

    const vec3dx8 av = {
        {1, 2, 3, 4, 5, 6, 7, 8},
        {2, 3, 4, 5, 6, 7, 8, 9},
        {3, 4, 5, 6, 7, 8, 9, 10}
    };

    const vec3dx8 bv = {
        {4, 5, 6, 7, 8, 9, 10, 11},
        {5, 6, 7, 8, 9, 10, 11, 12},
        {6, 7, 8, 9, 10, 11, 12, 13}
    };

    vec3dx8 r;
    vec3dx8 expected;

    for (int i = 0; i < 8; ++i) {
        vec3d va = {av.x[i], av.y[i], av.z[i]};
        vec3d vb = {bv.x[i], bv.y[i], bv.z[i]};
        vec3d e = vec3d_cross(va, vb);

        expected.x[i] = e.x;
        expected.y[i] = e.y;
        expected.z[i] = e.z;
    }

    vec3dx8_cross(&av, &bv, &r);
    check_vec3dx8(&r, &expected);
}

static void test_len_sq(void)
{
    const vec3d v = {2.0f, -4.0f, 6.0f};
    assert_near(vec3d_length_sq(v), 56.0f);

    const vec3dx8 av = {
        {1, 2, 3, 4, 5, 6, 7, 8},
        {-1, -2, -3, -4, -5, -6, -7, -8},
        {2, 4, 6, 8, 10, 12, 14, 16}
    };

    float r[8];
    float expected[8];

    for (int i = 0; i < 8; ++i) {
        expected[i] =
            av.x[i] * av.x[i] +
            av.y[i] * av.y[i] +
            av.z[i] * av.z[i];
    }

    vec3dx8_length_sq(&av, r);

    for (int i = 0; i < 8; ++i) {
        assert_near(r[i], expected[i]);
    }
}

static void test_len(void)
{
    const vec3d v = {3.0f, 4.0f, 0.0f};
    assert_near(vec3d_length(v), 5.0f);

    const vec3dx8 av = {
        {3, 5, 8, 0, 1, 2, 6, 9},
        {4, 12, 15, 0, 0, 0, 8, 12},
        {0, 0, 0, 0, 0, 0, 0, 20}
    };

    float r[8];
    float expected[8];

    for (int i = 0; i < 8; ++i) {
        vec3d v_lane = {av.x[i], av.y[i], av.z[i]};
        expected[i] = vec3d_length(v_lane);
    }

    vec3dx8_length(&av, r);

    for (int i = 0; i < 8; ++i) {
        assert_near(r[i], expected[i]);
    }
}

static void test_norm(void)
{
    const vec3d v = {3.0f, 4.0f, 0.0f};

    check_vec3d(vec3d_normalize(v), (vec3d){0.6f, 0.8f, 0.0f});

    const vec3dx8 av = {
        {3, 5, 8, 1, 0, 2, 6, 9},
        {4, 12, 15, 0, 0, 0, 8, 12},
        {0, 0, 0, 0, 0, 0, 0, 20}
    };

    vec3dx8 r;
    vec3dx8 expected;

    for (int i = 0; i < 8; ++i) {
        vec3d v_lane = {av.x[i], av.y[i], av.z[i]};
        vec3d e = vec3d_normalize(v_lane);

        expected.x[i] = e.x;
        expected.y[i] = e.y;
        expected.z[i] = e.z;
    }

    vec3dx8_normalize(&av, &r);
    check_vec3dx8(&r, &expected);
}

static void test_dist_sq(void)
{
    const vec3d a = {1.0f, 2.0f, 3.0f};
    const vec3d b = {4.0f, 6.0f, 3.0f};

    assert_near(vec3d_dist_sq(a, b), 25.0f);

    const vec3dx8 av = {
        {1, 2, 3, 4, 5, 6, 7, 8},
        {2, 3, 4, 5, 6, 7, 8, 9},
        {3, 4, 5, 6, 7, 8, 9, 10}
    };

    const vec3dx8 bv = {
        {4, 4, 4, 4, 4, 4, 4, 4},
        {6, 6, 6, 6, 6, 6, 6, 6},
        {3, 3, 3, 3, 3, 3, 3, 3}
    };

    float r[8];
    float expected[8];

    for (int i = 0; i < 8; ++i) {
        vec3d va = {av.x[i], av.y[i], av.z[i]};
        vec3d vb = {bv.x[i], bv.y[i], bv.z[i]};
        expected[i] = vec3d_dist_sq(va, vb);
    }

    vec3dx8_dist_sq(&av, &bv, r);

    for (int i = 0; i < 8; ++i) {
        assert_near(r[i], expected[i]);
    }
}

static void test_dist(void)
{
    const vec3d a = {1.0f, 2.0f, 3.0f};
    const vec3d b = {4.0f, 6.0f, 3.0f};

    assert_near(vec3d_dist(a, b), 5.0f);

    const vec3dx8 av = {
        {1, 2, 3, 4, 5, 6, 7, 8},
        {2, 3, 4, 5, 6, 7, 8, 9},
        {3, 4, 5, 6, 7, 8, 9, 10}
    };

    const vec3dx8 bv = {
        {4, 4, 4, 4, 4, 4, 4, 4},
        {6, 6, 6, 6, 6, 6, 6, 6},
        {3, 3, 3, 3, 3, 3, 3, 3}
    };

    float r[8];
    float expected[8];

    for (int i = 0; i < 8; ++i) {
        vec3d va = {av.x[i], av.y[i], av.z[i]};
        vec3d vb = {bv.x[i], bv.y[i], bv.z[i]};
        expected[i] = vec3d_dist(va, vb);
    }

    vec3dx8_dist(&av, &bv, r);

    for (int i = 0; i < 8; ++i) {
        assert_near(r[i], expected[i]);
    }
}

static void test_lerp_clamped(void)
{
    const vec3d a = {0.0f, 10.0f, 20.0f};
    const vec3d b = {10.0f, 20.0f, 30.0f};

    check_vec3d(vec3d_lerp_clamped(a, b, 0.5f),
                (vec3d){5.0f, 15.0f, 25.0f});

    check_vec3d(vec3d_lerp_clamped(a, b, -1.0f), a);
    check_vec3d(vec3d_lerp_clamped(a, b, 2.0f), b);

    const vec3dx8 av = {
        {0, 1, 2, 3, 4, 5, 6, 7},
        {10, 11, 12, 13, 14, 15, 16, 17},
        {20, 21, 22, 23, 24, 25, 26, 27}
    };

    const vec3dx8 bv = {
        {10, 11, 12, 13, 14, 15, 16, 17},
        {20, 21, 22, 23, 24, 25, 26, 27},
        {30, 31, 32, 33, 34, 35, 36, 37}
    };

    float t = 0.5f;

    float tx8[8] = {
        t, t, t, t, t, t, t, t
    };

    vec3dx8 r;
    vec3dx8 expected;

    for (int i = 0; i < 8; ++i) {
        vec3d va = {av.x[i], av.y[i], av.z[i]};
        vec3d vb = {bv.x[i], bv.y[i], bv.z[i]};
        vec3d e = vec3d_lerp_clamped(va, vb, t);

        expected.x[i] = e.x;
        expected.y[i] = e.y;
        expected.z[i] = e.z;
    }

    vec3dx8_lerp_clamped(&av, &bv, tx8, &r);
    check_vec3dx8(&r, &expected);
}

static void test_lerp_unclamped(void)
{
    const vec3d a = {0.0f, 10.0f, 20.0f};
    const vec3d b = {10.0f, 20.0f, 30.0f};

    check_vec3d(vec3d_lerp_unclamped(a, b, 0.5f),
                (vec3d){5.0f, 15.0f, 25.0f});

    check_vec3d(vec3d_lerp_unclamped(a, b, 2.0f),
                (vec3d){20.0f, 30.0f, 40.0f});

    const vec3dx8 av = {
        {0, 1, 2, 3, 4, 5, 6, 7},
        {10, 11, 12, 13, 14, 15, 16, 17},
        {20, 21, 22, 23, 24, 25, 26, 27}
    };

    const vec3dx8 bv = {
        {10, 11, 12, 13, 14, 15, 16, 17},
        {20, 21, 22, 23, 24, 25, 26, 27},
        {30, 31, 32, 33, 34, 35, 36, 37}
    };

    float t = 0.5f;

    float tx8[8] = {
        t, t, t, t, t, t, t, t
    };

    vec3dx8 r;
    vec3dx8 expected;

    for (int i = 0; i < 8; ++i) {
        vec3d va = {av.x[i], av.y[i], av.z[i]};
        vec3d vb = {bv.x[i], bv.y[i], bv.z[i]};
        vec3d e = vec3d_lerp_unclamped(va, vb, t);

        expected.x[i] = e.x;
        expected.y[i] = e.y;
        expected.z[i] = e.z;
    }

    vec3dx8_lerp_unclamped(&av, &bv, tx8, &r);
    check_vec3dx8(&r, &expected);
}

static void test_proj(void)
{
    const vec3d a = {3.0f, 4.0f, 0.0f};
    const vec3d b = {2.0f, 0.0f, 0.0f};

    check_vec3d(vec3d_proj(a, b), (vec3d){3.0f, 0.0f, 0.0f});

    const vec3dx8 av = {
        {3, 4, 5, 6, 7, 8, 9, 10},
        {4, 3, 2, 1, 0, 1, 2, 3},
        {0, 1, 2, 3, 4, 5, 6, 7}
    };

    const vec3dx8 bv = {
        {2, 3, 4, 5, 6, 7, 8, 9},
        {0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0}
    };

    vec3dx8 r;
    vec3dx8 expected;

    for (int i = 0; i < 8; ++i) {
        vec3d va = {av.x[i], av.y[i], av.z[i]};
        vec3d vb = {bv.x[i], bv.y[i], bv.z[i]};
        vec3d e = vec3d_proj(va, vb);

        expected.x[i] = e.x;
        expected.y[i] = e.y;
        expected.z[i] = e.z;
    }

    vec3dx8_proj(&av, &bv, &r);
    check_vec3dx8(&r, &expected);
}

static void test_proj_norm(void)
{
    const vec3d a = {3.0f, 4.0f, 0.0f};
    const vec3d b = {1.0f, 0.0f, 0.0f};

    check_vec3d(vec3d_proj_norm(a, b), (vec3d){3.0f, 0.0f, 0.0f});

    const vec3dx8 av = {
        {3, 4, 5, 6, 7, 8, 9, 10},
        {4, 3, 2, 1, 0, 1, 2, 3},
        {0, 1, 2, 3, 4, 5, 6, 7}
    };

    const vec3dx8 bv = {
        {1, 0, 0, 0, 1, 0, 0, 0},
        {0, 1, 0, 0, 0, 1, 0, 0},
        {0, 0, 1, 0, 0, 0, 1, 0}
    };

    vec3dx8 r;
    vec3dx8 expected;

    for (int i = 0; i < 8; ++i) {
        vec3d va = {av.x[i], av.y[i], av.z[i]};
        vec3d vb = {bv.x[i], bv.y[i], bv.z[i]};
        vec3d e = vec3d_proj_norm(va, vb);

        expected.x[i] = e.x;
        expected.y[i] = e.y;
        expected.z[i] = e.z;
    }

    vec3dx8_proj_norm(&av, &bv, &r);
    check_vec3dx8(&r, &expected);
}

static void test_reflect(void)
{
    const vec3d v = {1.0f, -1.0f, 0.0f};
    const vec3d n = {0.0f, 2.0f, 0.0f};

    check_vec3d(vec3d_reflect(v, n), (vec3d){1.0f, 1.0f, 0.0f});

    const vec3dx8 av = {
        {1, 2, 3, 4, 5, 6, 7, 8},
        {-1, -2, -3, -4, -5, -6, -7, -8},
        {0, 1, 2, 3, 4, 5, 6, 7}
    };

    const vec3dx8 bv = {
        {0, 0, 0, 0, 1, 1, 1, 1},
        {2, 2, 2, 2, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0}
    };

    vec3dx8 r;
    vec3dx8 expected;

    for (int i = 0; i < 8; ++i) {
        vec3d va = {av.x[i], av.y[i], av.z[i]};
        vec3d vb = {bv.x[i], bv.y[i], bv.z[i]};
        vec3d e = vec3d_reflect(va, vb);

        expected.x[i] = e.x;
        expected.y[i] = e.y;
        expected.z[i] = e.z;
    }

    vec3dx8_reflect(&av, &bv, &r);
    check_vec3dx8(&r, &expected);
}

static void test_reflect_norm(void)
{
    const vec3d v = {1.0f, -1.0f, 0.0f};
    const vec3d n = {0.0f, 1.0f, 0.0f};

    check_vec3d(vec3d_reflect_norm(v, n), (vec3d){1.0f, 1.0f, 0.0f});

    const vec3dx8 av = {
        {1, 2, 3, 4, 5, 6, 7, 8},
        {-1, -2, -3, -4, -5, -6, -7, -8},
        {0, 1, 2, 3, 4, 5, 6, 7}
    };

    const vec3dx8 bv = {
        {0, 0, 0, 0, 1, 1, 1, 1},
        {1, 1, 1, 1, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0}
    };

    vec3dx8 r;
    vec3dx8 expected;

    for (int i = 0; i < 8; ++i) {
        vec3d va = {av.x[i], av.y[i], av.z[i]};
        vec3d vb = {bv.x[i], bv.y[i], bv.z[i]};
        vec3d e = vec3d_reflect_norm(va, vb);

        expected.x[i] = e.x;
        expected.y[i] = e.y;
        expected.z[i] = e.z;
    }

    vec3dx8_reflect_norm(&av, &bv, &r);
    check_vec3dx8(&r, &expected);
}

static void test_refract_norm(void)
{
    const vec3d incident = {0.0f, -1.0f, 0.0f};
    const vec3d normal = {0.0f, 1.0f, 0.0f};

    check_vec3d(
        vec3d_refract_norm(incident, normal, 1.0f),
        (vec3d){0.0f, -1.0f, 0.0f}
    );

    const vec3dx8 iv = {
        {0, 0, 0, 0, 0, 0, 0, 0},
        {-1, -1, -1, -1, -1, -1, -1, -1},
        {0, 0, 0, 0, 0, 0, 0, 0}
    };

    const vec3dx8 nv = {
        {0, 0, 0, 0, 0, 0, 0, 0},
        {1, 1, 1, 1, 1, 1, 1, 1},
        {0, 0, 0, 0, 0, 0, 0, 0}
    };

    const float eta = 1.0f;
    vec3dx8 r;
    vec3dx8 expected;

    for (int i = 0; i < 8; ++i) {
        vec3d vi = {iv.x[i], iv.y[i], iv.z[i]};
        vec3d ni = {nv.x[i], nv.y[i], nv.z[i]};
        vec3d e = vec3d_refract_norm(vi, ni, eta);

        expected.x[i] = e.x;
        expected.y[i] = e.y;
        expected.z[i] = e.z;
    }

    vec3dx8_refract_norm(&iv, &nv, eta, &r);
    check_vec3dx8(&r, &expected);

    /* Total internal reflection. */
    const vec3d tir_incident = {0.9f, -0.4358899f, 0.0f};
    const vec3d tir_normal = {0.0f, 1.0f, 0.0f};

    check_vec3d(
        vec3d_refract_norm(tir_incident, tir_normal, 1.5f),
        (vec3d){0.0f, 0.0f, 0.0f}
    );
}

void test_vector(void);

void test_vector(void)
{
    puts("Testing sum");
    test_sum();

    puts("Testing dot");
    test_dot();

    puts("Testing cross");
    test_cross();

    puts("Testing len_sq");
    test_len_sq();

    puts("Testing len");
    test_len();

    puts("Testing norm");
    test_norm();

    puts("Testing dist_sq");
    test_dist_sq();

    puts("Testing dist");
    test_dist();

    puts("Testing lerp_clamped");
    test_lerp_clamped();

    puts("Testing lerp_unclamped");
    test_lerp_unclamped();

    puts("Testing proj");
    test_proj();

    puts("Testing proj_norm");
    test_proj_norm();

    puts("Testing reflect");
    test_reflect();

    puts("Testing reflect_norm");
    test_reflect_norm();

    puts("Testing refract_norm");
    test_refract_norm();
}