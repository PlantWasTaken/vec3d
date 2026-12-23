#include <vec3d/comp.h>
#include <vec3d/constants.h>
#include <vec3d/types.h>

#include <assert.h>
#include <math.h>
#include <stdio.h>

void assert_near(float actual, float expected)
{
    if (fabsf(actual - expected) > EPSILON) {
        printf(
            "Assertion failed: values are not approximately equal.\n"
            "  Expected: %f\n"
            "  Actual:   %f\n"
            "  Difference: %f\n"
            "  Tolerance:  %f\n",
            (double)expected,
            (double)actual,
            (double)fabsf(actual - expected),
            (double)EPSILON
        );

        assert(fabsf(actual - expected) <= EPSILON);
    }
}

void check_vec3d(vec3d actual, vec3d expected)
{
    if (fabsf(actual.x - expected.x) > EPSILON ||
        fabsf(actual.y - expected.y) > EPSILON ||
        fabsf(actual.z - expected.z) > EPSILON)
    {
        printf("Expected: (%f, %f, %f)\n",
            (double)expected.x, (double)expected.y, (double)expected.z);

        printf("Actual:   (%f, %f, %f)\n",
            (double)actual.x, (double)actual.y, (double)actual.z);
    }

    assert(fabsf(actual.x - expected.x) <= EPSILON);
    assert(fabsf(actual.y - expected.y) <= EPSILON);
    assert(fabsf(actual.z - expected.z) <= EPSILON);
}

void check_vec3dx8(const vec3dx8 *actual, const vec3dx8 *expected)
{
    for (int i = 0; i < 8; ++i)
    {
        if (fabsf(actual->x[i] - expected->x[i]) > EPSILON)
        {
            printf("X[%d] expected: %f, actual: %f\n",
                   i, (double)expected->x[i], (double)actual->x[i]);
        }

        if (fabsf(actual->y[i] - expected->y[i]) > EPSILON)
        {
            printf("Y[%d] expected: %f, actual: %f\n",
                   i, (double)expected->y[i], (double)actual->y[i]);
        }

        if (fabsf(actual->z[i] - expected->z[i]) > EPSILON)
        {
            printf("Z[%d] expected: %f, actual: %f\n",
                   i, (double)expected->z[i], (double)actual->z[i]);
        }

        assert_near(actual->x[i], expected->x[i]);
        assert_near(actual->y[i], expected->y[i]);
        assert_near(actual->z[i], expected->z[i]);
    }
}

float clamp(float t) {
    return fminf(1.0f, fmaxf(0.0f, t));
}