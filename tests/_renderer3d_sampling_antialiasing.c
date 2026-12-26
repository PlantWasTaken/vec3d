#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <stdint.h>

#include <renderer3d/sampling/antialiasing.h>
#include <renderer3d/sampling/blue_noise.h>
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

static void test_blue_noise_sample_stratification(void) {
    puts("Testing blue-noise sample stratification");

    const uint32_t sample_count = 16U;
    int seen_x[16] = {0};
    int seen_y[16] = {0};
    for (uint32_t sample = 0U; sample < sample_count; sample++) {
        const vec3d offset = antialiasing_sample_blue_noise(
            sample,
            sample_count,
            23U,
            41U
        );
        assert(offset.x >= -0.5f && offset.x < 0.5f);
        assert(offset.y >= -0.5f && offset.y < 0.5f);
        const uint32_t bin_x = (uint32_t)((offset.x + 0.5f) * 16.0f);
        const uint32_t bin_y = (uint32_t)((offset.y + 0.5f) * 16.0f);
        assert(bin_x < sample_count && bin_y < sample_count);
        assert(seen_x[bin_x] == 0);
        assert(seen_y[bin_y] == 0);
        seen_x[bin_x] = 1;
        seen_y[bin_y] = 1;
    }

    for (uint32_t bin = 0U; bin < sample_count; bin++) {
        assert(seen_x[bin] == 1);
        assert(seen_y[bin] == 1);
    }

    const vec3d first_pixel = antialiasing_sample_blue_noise(
        0U, 8U, 23U, 41U
    );
    const vec3d neighbor_pixel = antialiasing_sample_blue_noise(
        0U, 8U, 24U, 41U
    );
    assert(
        fabsf(first_pixel.x - neighbor_pixel.x) > 1e-5f ||
        fabsf(first_pixel.y - neighbor_pixel.y) > 1e-5f
    );
    check_vec3d(
        antialiasing_sample_blue_noise(0U, 0U, 0U, 0U),
        (vec3d){0.0f, 0.0f, 0.0f}
    );
}

static void test_blue_noise_sample_x8_matches_scalar(void) {
    puts("Testing blue-noise sample x8 matches scalar");

    const uint32_t indices[8] = {0U, 1U, 2U, 3U, 4U, 5U, 6U, 7U};
    const uint32_t counts[8] = {8U, 8U, 8U, 8U, 8U, 8U, 8U, 8U};
    const uint32_t pixel_x[8] = {0U, 1U, 2U, 63U, 64U, 127U, 255U, 1024U};
    const uint32_t pixel_y[8] = {0U, 1U, 7U, 9U, 64U, 127U, 511U, 768U};
    vec3dx8 offsets = {0};

    antialiasing_sample_blue_noise_x8(
        indices,
        counts,
        pixel_x,
        pixel_y,
        &offsets
    );

    for (uint32_t lane = 0U; lane < 8U; lane++) {
        const vec3d expected = antialiasing_sample_blue_noise(
            indices[lane],
            counts[lane],
            pixel_x[lane],
            pixel_y[lane]
        );
        check_vec3d(
            (vec3d){offsets.x[lane], offsets.y[lane], offsets.z[lane]},
            expected
        );
    }
}

static void test_blue_noise_path_dimensions_x8(void) {
    puts("Testing blue-noise path dimensions scalar/x8");
    const uint32_t indices[8] = {0U, 1U, 2U, 3U, 4U, 5U, 6U, 7U};
    const uint32_t counts[8] = {8U, 8U, 8U, 8U, 8U, 8U, 8U, 8U};
    const uint32_t pixel_x[8] = {2U, 5U, 8U, 13U, 21U, 34U, 55U, 89U};
    const uint32_t pixel_y[8] = {3U, 7U, 11U, 19U, 31U, 47U, 71U, 107U};
    vec3dx8 samples = {0};

    renderer3d_blue_noise_sample3d_x8(
        indices,
        counts,
        pixel_x,
        pixel_y,
        4U,
        &samples
    );

    for (uint32_t lane = 0U; lane < 8U; lane++) {
        const vec3d expected = renderer3d_blue_noise_sample3d(
            indices[lane],
            counts[lane],
            pixel_x[lane],
            pixel_y[lane],
            4U
        );
        check_vec3d(
            (vec3d){samples.x[lane], samples.y[lane], samples.z[lane]},
            expected
        );
        assert(samples.x[lane] >= 0.0f && samples.x[lane] < 1.0f);
        assert(samples.y[lane] >= 0.0f && samples.y[lane] < 1.0f);
        assert(samples.z[lane] >= 0.0f && samples.z[lane] < 1.0f);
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
    test_blue_noise_sample_stratification();
    test_blue_noise_sample_x8_matches_scalar();
    test_blue_noise_path_dimensions_x8();
    test_antialiasing_sample_x8_null_args();
}
