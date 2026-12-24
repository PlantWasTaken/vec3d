#include <stdio.h>
#include <math.h>
#include <immintrin.h>
#include <assert.h>

#include <m256/root.h>

#include <vec3d/constants.h>
#include <vec3d/comp.h>

static void test_cbrtf_zero(void)
{
    const __m256 input = _mm256_setzero_ps();
    const __m256 result = rt_mm256_cbrtf_approx(input);

    float values[8];
    _mm256_storeu_ps(values, result);

    for (int i = 0; i < 8; ++i) {
        assert_near(values[i], 0.0f);
    }
}

static void test_cbrtf_one(void)
{
    const __m256 input = _mm256_set1_ps(1.0f);
    const __m256 result = rt_mm256_cbrtf_approx(input);

    float values[8];
    _mm256_storeu_ps(values, result);

    for (int i = 0; i < 8; ++i) {
        assert_near(values[i], 1.0f);
    }
}

static void test_cbrtf_fractional(void)
{
    const float input[8] = {
        0.001f, 0.008f, 0.027f, 0.064f,
        0.125f, 0.216f, 0.343f, 0.512f
    };

    const __m256 a = _mm256_loadu_ps(input);
    const __m256 result = rt_mm256_cbrtf_approx(a);

    float values[8];
    _mm256_storeu_ps(values, result);

    for (int i = 0; i < 8; ++i) {
        assert_near(values[i], cbrtf(input[i]));
    }
}

static void test_cbrtf_small_values(void)
{
    const float input[8] = {
        1e-3f, 1e-6f, 1e-9f, 1e-12f,
        1e-15f, 1e-18f, 1e-24f, 1e-30f
    };

    const __m256 a = _mm256_loadu_ps(input);
    const __m256 result = rt_mm256_cbrtf_approx(a);

    float values[8];
    _mm256_storeu_ps(values, result);

    for (int i = 0; i < 8; ++i) {
        assert_near(values[i], cbrtf(input[i]));
    }
}

static void test_cbrtf_mixed_lanes(void)
{
    const float input[8] = {
        0.0f, 0.001f, 0.01f, 0.1f,
        0.25f, 0.5f, 0.75f, 1.0f
    };

    const __m256 a = _mm256_loadu_ps(input);
    const __m256 result = rt_mm256_cbrtf_approx(a);

    float values[8];
    _mm256_storeu_ps(values, result);

    for (int i = 0; i < 8; ++i) {
        assert_near(values[i], cbrtf(input[i]));
    }
}

static void test_cbrtf_monotonicity(void)
{
    const float input[8] = {
        0.01f, 0.02f, 0.03f, 0.04f,
        0.05f, 0.06f, 0.07f, 0.08f
    };

    const __m256 a = _mm256_loadu_ps(input);
    const __m256 result = rt_mm256_cbrtf_approx(a);

    float values[8];
    _mm256_storeu_ps(values, result);

    for (int i = 1; i < 8; ++i) {
        assert(values[i] > values[i - 1]);
    }
}

void test_cbrtf_approx(void);

void test_cbrtf_approx(void)
{
    puts("Testing cbrtf zero");
    test_cbrtf_zero();

    puts("Testing cbrtf one");
    test_cbrtf_one();

    puts("Testing cbrtf fractional values");
    test_cbrtf_fractional();

    puts("Testing cbrtf small values");
    test_cbrtf_small_values();

    puts("Testing cbrtf mixed SIMD lanes");
    test_cbrtf_mixed_lanes();

    puts("Testing cbrtf monotonicity");
    test_cbrtf_monotonicity();
}