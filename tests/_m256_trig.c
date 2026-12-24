
#include <stdio.h>
#include <math.h>
#include <immintrin.h>
#include <assert.h>

#include <m256/trig.h>

#include <vec3d/constants.h>
#include <vec3d/comp.h>

static void test_sinf_approx(void)
{
    printf("Testing sinf approximation\n");

    const float values[8] = {
        0.0f,
        HALF_PI,
        PI,
        3.0f * HALF_PI,
        PI2,
        -HALF_PI,
        -PI,
        -PI2
    };

    __m256 input = _mm256_loadu_ps(values);
    __m256 result = rt_mm256_sinf_approx(input);

    float actual[8];
    _mm256_storeu_ps(actual, result);

    for (int i = 0; i < 8; ++i)
    {
        const float expected = sinf(values[i]);
        assert_near(actual[i], expected);
    }

    printf("sinf approximation passed\n");
}

static void test_cosf_approx(void)
{
    printf("Testing cosf approximation\n");

    const float values[8] = {
        0.0f,
        HALF_PI,
        PI,
        3.0f * HALF_PI,
        PI2,
        -HALF_PI,
        -PI,
        -PI2
    };

    __m256 input = _mm256_loadu_ps(values);
    __m256 result = rt_mm256_cosf_approx(input);

    float actual[8];
    _mm256_storeu_ps(actual, result);

    for (int i = 0; i < 8; ++i)
    {
        const float expected = cosf(values[i]);
        assert_near(actual[i], expected);
    }

    printf("cosf approximation passed\n");
}

static void test_trig_approx_fractional(void)
{
    printf("Testing fractional trig values\n");

    const float values[8] = {
        0.1f,
        0.25f,
        0.5f,
        0.75f,
        1.0f,
        1.25f,
        2.0f,
        2.5f
    };

    const __m256 input = _mm256_loadu_ps(values);

    float sin_actual[8];
    float cos_actual[8];

    _mm256_storeu_ps(sin_actual, rt_mm256_sinf_approx(input));
    _mm256_storeu_ps(cos_actual, rt_mm256_cosf_approx(input));

    for (int i = 0; i < 8; ++i)
    {
        assert_near(sin_actual[i], sinf(values[i]));
        assert_near(cos_actual[i], cosf(values[i]));
    }

    printf("Fractional trig values passed\n");
}

static void test_trig_approx_negative(void)
{
    printf("Testing negative trig values\n");

    const float values[8] = {
        -0.1f,
        -0.25f,
        -0.5f,
        -0.75f,
        -1.0f,
        -1.25f,
        -2.0f,
        -2.5f
    };

    const __m256 input = _mm256_loadu_ps(values);

    float sin_actual[8];
    float cos_actual[8];

    _mm256_storeu_ps(sin_actual, rt_mm256_sinf_approx(input));
    _mm256_storeu_ps(cos_actual, rt_mm256_cosf_approx(input));

    for (int i = 0; i < 8; ++i)
    {
        assert_near(sin_actual[i], sinf(values[i]));
        assert_near(cos_actual[i], cosf(values[i]));
    }

    printf("Negative trig values passed\n");
}

void test_m256_trig(void);

void test_m256_trig(void)
{
    test_sinf_approx();
    test_cosf_approx();
    test_trig_approx_fractional();
    test_trig_approx_negative();
}
