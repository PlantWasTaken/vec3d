#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <stdint.h>

#include <renderer3d/sampling/antialiasing.h>
#include <vec3d/comp.h>

static float test_radical_inverse(uint32_t index) {
    index = (index << 16) | (index >> 16);

    index = ((index & 0x00FF00FFu) << 8) |
            ((index & 0xFF00FF00u) >> 8);

    index = ((index & 0x0F0F0F0Fu) << 4) |
            ((index & 0xF0F0F0F0u) >> 4);

    index = ((index & 0x33333333u) << 2) |
            ((index & 0xCCCCCCCCu) >> 2);

    index = ((index & 0x55555555u) << 1) |
            ((index & 0xAAAAAAAAu) >> 1);

    return (float)index * 2.3283064365386963e-10f;
}

static void test_antialiasing_sample_basic(void) {
    puts("Testing antialiasing_sample basic");

    const vec3d sample = antialiasing_sample(3U, 8U);

    assert_near(sample.x, ((3.0f + 0.5f) / 8.0f) - 0.5f);
    assert_near(sample.y, test_radical_inverse(3U) - 0.5f);
    assert_near(sample.z, 0.0f);
}

static void test_antialiasing_sample_invalid(void) {
    puts("Testing antialiasing_sample invalid");

    check_vec3d(antialiasing_sample(0U, 0U), (vec3d){0.0f, 0.0f, 0.0f});
    check_vec3d(antialiasing_sample(8U, 8U), (vec3d){0.0f, 0.0f, 0.0f});
}

static void test_antialiasing_sample_x8_matches_scalar(void) {
    puts("Testing antialiasing_sample_x8 matches scalar");

    const uint32_t indices[8] = {0U, 1U, 2U, 3U, 4U, 5U, 6U, 7U};
    const uint32_t counts[8] = {8U, 8U, 8U, 8U, 8U, 8U, 8U, 8U};
    vec3dx8 offsets = {0};

    antialiasing_sample_x8(indices, counts, &offsets);

    for (uint32_t i = 0; i < 8U; i++) {
        const vec3d expected = antialiasing_sample(indices[i], counts[i]);
        check_vec3d((vec3d){offsets.x[i], offsets.y[i], offsets.z[i]}, expected);
    }
}

static void test_antialiasing_sample_x8_invalid(void) {
    puts("Testing antialiasing_sample_x8 invalid");

    const uint32_t indices[8] = {0U, 9U, 1U, 100U, 2U, 3U, 4U, 5U};
    const uint32_t counts[8] = {8U, 8U, 0U, 8U, 8U, 8U, 8U, 8U};
    vec3dx8 offsets = {0};

    antialiasing_sample_x8(indices, counts, &offsets);

    for (uint32_t i = 0; i < 8U; i++) {
        const vec3d expected = antialiasing_sample(indices[i], counts[i]);
        check_vec3d((vec3d){offsets.x[i], offsets.y[i], offsets.z[i]}, expected);
    }
}

static void test_antialiasing_sample_x8_null_args(void) {
    puts("Testing antialiasing_sample_x8 null args");

    const uint32_t indices[8] = {0U};
    const uint32_t counts[8] = {8U};
    vec3dx8 offsets = {0};

    offsets.x[0] = 42.0f;

    antialiasing_sample_x8(NULL, counts, &offsets);
    assert_near(offsets.x[0], 42.0f);

    antialiasing_sample_x8(indices, NULL, &offsets);
    assert_near(offsets.x[0], 42.0f);

    antialiasing_sample_x8(indices, counts, NULL);
    assert_near(offsets.x[0], 42.0f);
}

void test_renderer3d_sampling_antialiasing(void);
void test_renderer3d_sampling_antialiasing(void) {
    puts("Testing renderer3d sampling antialiasing");

    test_antialiasing_sample_basic();
    test_antialiasing_sample_invalid();
    test_antialiasing_sample_x8_matches_scalar();
    test_antialiasing_sample_x8_invalid();
    test_antialiasing_sample_x8_null_args();
}
