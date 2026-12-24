
#include <math.h>
#include <stdio.h>

#include <vec3d/rotate.h> 
#include <vec3d/comp.h>
#include <vec3d/constants.h>

static void test_rotate_x(void)
{
    const float angle = PI / 2.0f;

    /* Scalar: 90 degrees around X. */
    const vec3d v = {1.0f, 2.0f, 3.0f};

    check_vec3d(
        vec3d_rotate_x(v, angle),
        (vec3d){1.0f, -3.0f, 2.0f}
    );

    /* Scalar: identity rotation. */
    check_vec3d(
        vec3d_rotate_x(v, 0.0f),
        v
    );

    /* SIMD: eight different vectors. */
    const vec3dx8 av = {
        {1, 2, 3, 4, 5, 6, 7, 8},
        {2, 3, 4, 5, 6, 7, 8, 9},
        {3, 4, 5, 6, 7, 8, 9, 10}
    };

    vec3dx8 r;
    vec3dx8 expected;

    for (int i = 0; i < 8; ++i) {
        const vec3d lane = {
            av.x[i],
            av.y[i],
            av.z[i]
        };

        const vec3d result = vec3d_rotate_x(lane, angle);

        expected.x[i] = result.x;
        expected.y[i] = result.y;
        expected.z[i] = result.z;
    }

    vec3dx8_rotate_x(&av, angle, &r);
    check_vec3dx8(&r, &expected);

    /* SIMD: identity rotation. */
    vec3dx8_rotate_x(&av, 0.0f, &r);
    check_vec3dx8(&r, &av);
}

static void test_rotate_y(void)
{
    const float angle = PI / 2.0f;

    const vec3d v = {1.0f, 2.0f, 3.0f};

    check_vec3d(
        vec3d_rotate_y(v, angle),
        (vec3d){3.0f, 2.0f, -1.0f}
    );

    check_vec3d(
        vec3d_rotate_y(v, 0.0f),
        v
    );

    const vec3dx8 av = {
        {1, 2, 3, 4, 5, 6, 7, 8},
        {2, 3, 4, 5, 6, 7, 8, 9},
        {3, 4, 5, 6, 7, 8, 9, 10}
    };

    vec3dx8 r;
    vec3dx8 expected;

    for (int i = 0; i < 8; ++i) {
        const vec3d lane = {
            av.x[i],
            av.y[i],
            av.z[i]
        };

        const vec3d result = vec3d_rotate_y(lane, angle);

        expected.x[i] = result.x;
        expected.y[i] = result.y;
        expected.z[i] = result.z;
    }

    vec3dx8_rotate_y(&av, angle, &r);
    check_vec3dx8(&r, &expected);

    vec3dx8_rotate_y(&av, 0.0f, &r);
    check_vec3dx8(&r, &av);
}

static void test_rotate_z(void)
{
    const float angle = PI / 2.0f;

    const vec3d v = {1.0f, 2.0f, 3.0f};

    check_vec3d(
        vec3d_rotate_z(v, angle),
        (vec3d){-2.0f, 1.0f, 3.0f}
    );

    check_vec3d(
        vec3d_rotate_z(v, 0.0f),
        v
    );

    const vec3dx8 av = {
        {1, 2, 3, 4, 5, 6, 7, 8},
        {2, 3, 4, 5, 6, 7, 8, 9},
        {3, 4, 5, 6, 7, 8, 9, 10}
    };

    vec3dx8 r;
    vec3dx8 expected;

    for (int i = 0; i < 8; ++i) {
        const vec3d lane = {
            av.x[i],
            av.y[i],
            av.z[i]
        };

        const vec3d result = vec3d_rotate_z(lane, angle);

        expected.x[i] = result.x;
        expected.y[i] = result.y;
        expected.z[i] = result.z;
    }

    vec3dx8_rotate_z(&av, angle, &r);
    check_vec3dx8(&r, &expected);

    vec3dx8_rotate_z(&av, 0.0f, &r);
    check_vec3dx8(&r, &av);
}

static void test_rotate_axis(void)
{
    const float angle = PI / 2.0f;

    const vec3d v = {1.0f, 2.0f, 3.0f};

    /* Rotation around normalized Z axis. */
    check_vec3d(
        vec3d_rotate_axis(v, (vec3d){0.0f, 0.0f, 1.0f}, angle),
        (vec3d){-2.0f, 1.0f, 3.0f}
    );

    /* Rotation around non-normalized Z axis. */
    check_vec3d(
        vec3d_rotate_axis(v, (vec3d){0.0f, 0.0f, 5.0f}, angle),
        (vec3d){-2.0f, 1.0f, 3.0f}
    );

    /* Rotation around normalized X axis. */
    check_vec3d(
        vec3d_rotate_axis(v, (vec3d){1.0f, 0.0f, 0.0f}, angle),
        (vec3d){1.0f, -3.0f, 2.0f}
    );

    /* Rotation around normalized Y axis. */
    check_vec3d(
        vec3d_rotate_axis(v, (vec3d){0.0f, 1.0f, 0.0f}, angle),
        (vec3d){3.0f, 2.0f, -1.0f}
    );

    /* Identity rotation. */
    check_vec3d(
        vec3d_rotate_axis(v, (vec3d){1.0f, 2.0f, 3.0f}, 0.0f),
        v
    );

    /* Arbitrary axis: 120 degrees around (1,1,1). */
    check_vec3d(
        vec3d_rotate_axis(
            (vec3d){1.0f, 0.0f, 0.0f},
            (vec3d){1.0f, 1.0f, 1.0f},
            120.0f * DEG_TO_RAD
        ),
        (vec3d){0.0f, 1.0f, 0.0f}
    );

    /* SIMD: eight vectors and eight different axes. */
    const vec3dx8 av = {
        {1, 2, 3, 4, 5, 6, 7, 8},
        {2, 3, 4, 5, 6, 7, 8, 9},
        {3, 4, 5, 6, 7, 8, 9, 10}
    };

    const vec3dx8 axes = {
        {1, 0, 0, 1, 1, 2, 3, 1},
        {0, 1, 0, 1, 2, 1, 2, 3},
        {0, 0, 1, 1, 3, 2, 1, 2}
    };

    vec3dx8 r;
    vec3dx8 expected;

    for (int i = 0; i < 8; ++i) {
        const vec3d lane = {
            av.x[i],
            av.y[i],
            av.z[i]
        };

        const vec3d axis = {
            axes.x[i],
            axes.y[i],
            axes.z[i]
        };

        const vec3d result = vec3d_rotate_axis(lane, axis, angle);

        expected.x[i] = result.x;
        expected.y[i] = result.y;
        expected.z[i] = result.z;
    }

    vec3dx8_rotate_axis(&av, &axes, angle, &r);
    check_vec3dx8(&r, &expected);

    /* SIMD: identity rotation. */
    vec3dx8_rotate_axis(&av, &axes, 0.0f, &r);
    check_vec3dx8(&r, &av);
}

/* Test entrypoint. */

void test_rotation(void);

void test_rotation(void)
{
    puts("Testing rotate_x");
    test_rotate_x();

    puts("Testing rotate_y");
    test_rotate_y();

    puts("Testing rotate_z");
    test_rotate_z();

    puts("Testing rotate_axis");
    test_rotate_axis();
}
