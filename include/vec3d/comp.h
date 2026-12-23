#ifndef COMP_H
#define COMP_H

#include <assert.h>
#include <stdio.h>

#include <vec3d/vec3d.h>
#include <vec3d/constants.h>

#define ASSERT_NEAR(a, b) assert(fabsf((a) - (b)) <= EPSILON)

static void check_vec3d(vec3d actual, vec3d expected)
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

static void check_vec3dx8(const vec3dx8 *actual, const vec3dx8 *expected)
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

        ASSERT_NEAR(actual->x[i], expected->x[i]);
        ASSERT_NEAR(actual->y[i], expected->y[i]);
        ASSERT_NEAR(actual->z[i], expected->z[i]);
    }
}

#endif