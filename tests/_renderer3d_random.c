#include <stdio.h>
#include <stdint.h>
#include <assert.h>
#include <math.h>

#include <renderer3d/random/random.h>

static void test_renderer3d_rng_range(void) {
    puts("Testing renderer3d_rng_range");

    renderer3d_rng rng;
    renderer3d_rng_seed(&rng, 12345U);

    for (uint32_t i = 0; i < 10000U; i++) {
        const float value = renderer3d_rng_next_float(&rng);

        assert(value >= 0.0f);
        assert(value < 1.0f);
    }
}

static void test_renderer3d_rng_determinism(void) {
    puts("Testing renderer3d_rng_determinism");

    renderer3d_rng a;
    renderer3d_rng b;

    renderer3d_rng_seed(&a, 12345U);
    renderer3d_rng_seed(&b, 12345U);

    for (uint32_t i = 0; i < 1000U; i++) {
        assert(
            renderer3d_rng_next_u32(&a) ==
            renderer3d_rng_next_u32(&b)
        );
    }
}

static void test_renderer3d_rng_seed_independence(void) {
    puts("Testing renderer3d_rng_seed_independence");

    renderer3d_rng a;
    renderer3d_rng b;

    renderer3d_rng_seed(&a, 12345U);
    renderer3d_rng_seed(&b, 54321U);

    uint32_t differences = 0U;

    for (uint32_t i = 0; i < 100U; i++) {
        if (renderer3d_rng_next_u32(&a) !=
            renderer3d_rng_next_u32(&b)) {
            differences++;
        }
    }

    assert(differences == 100U);
}

static void test_renderer3d_rng_x8_range(void) {
    puts("Testing renderer3d_rng_x8_range");

    renderer3d_rngx8 rng;

    const uint32_t seeds[8] = {
        1U, 2U, 3U, 4U,
        5U, 6U, 7U, 8U
    };

    float values[8];

    renderer3d_rng_seed_x8(&rng, seeds);

    for (uint32_t iteration = 0; iteration < 10000U; iteration++) {
        renderer3d_rng_next_float_x8(&rng, values);

        for (uint32_t lane = 0; lane < 8U; lane++) {
            assert(values[lane] >= 0.0f);
            assert(values[lane] < 1.0f);
        }
    }
}

static void test_renderer3d_rng_x8_matches_scalar(void) {
    puts("Testing renderer3d_rng_x8_matches_scalar");

    renderer3d_rngx8 rng_x8;
    renderer3d_rng rng[8];

    const uint32_t seeds[8] = {
        100U, 200U, 300U, 400U,
        500U, 600U, 700U, 800U
    };

    float values[8];

    renderer3d_rng_seed_x8(&rng_x8, seeds);

    for (uint32_t lane = 0; lane < 8U; lane++) {
        renderer3d_rng_seed(&rng[lane], seeds[lane]);
    }

    for (uint32_t iteration = 0; iteration < 1000U; iteration++) {
        renderer3d_rng_next_float_x8(&rng_x8, values);

        for (uint32_t lane = 0; lane < 8U; lane++) {
            const float expected =
                renderer3d_rng_next_float(&rng[lane]);

            assert(fabsf(values[lane] - expected) < 1e-6f);
        }
    }
}

static void test_renderer3d_rng_x8_independence(void) {
    puts("Testing renderer3d_rng_x8_independence");

    renderer3d_rngx8 rng_a;
    renderer3d_rngx8 rng_b;

    const uint32_t seeds_a[8] = {
        1U, 2U, 3U, 4U,
        5U, 6U, 7U, 8U
    };

    const uint32_t seeds_b[8] = {
        1U, 2U, 3U, 4U,
        5U, 6U, 7U, 8U
    };

    float values_a[8];
    float values_b[8];

    renderer3d_rng_seed_x8(&rng_a, seeds_a);
    renderer3d_rng_seed_x8(&rng_b, seeds_b);

    for (uint32_t iteration = 0; iteration < 1000U; iteration++) {
        renderer3d_rng_next_float_x8(&rng_a, values_a);
        renderer3d_rng_next_float_x8(&rng_b, values_b);

        for (uint32_t lane = 0; lane < 8U; lane++) {
            assert(fabsf(values_a[lane] - values_b[lane]) < 1e-6f);
        }
    }
}

static void test_renderer3d_rng_x8_u32_matches_scalar(void) {
    puts("Testing renderer3d_rng_x8_u32_matches_scalar");

    renderer3d_rngx8 rng_x8;
    renderer3d_rng rng[8];

    const uint32_t seeds[8] = {
        100U, 200U, 300U, 400U,
        500U, 600U, 700U, 800U
    };

    uint32_t values[8];

    renderer3d_rng_seed_x8(&rng_x8, seeds);

    for (uint32_t lane = 0; lane < 8U; lane++) {
        renderer3d_rng_seed(&rng[lane], seeds[lane]);
    }

    for (uint32_t iteration = 0; iteration < 1000U; iteration++) {
        renderer3d_rng_next_u32_x8(&rng_x8, values);

        for (uint32_t lane = 0; lane < 8U; lane++) {
            const uint32_t expected =
                renderer3d_rng_next_u32(&rng[lane]);

            assert(values[lane] == expected);
        }
    }
}

void test_renderer3d_random(void);
void test_renderer3d_random(void) {
    puts("Testing renderer3d_random");

    test_renderer3d_rng_range();
    test_renderer3d_rng_determinism();
    test_renderer3d_rng_seed_independence();
    test_renderer3d_rng_x8_range();
    test_renderer3d_rng_x8_matches_scalar();
    test_renderer3d_rng_x8_independence();
    test_renderer3d_rng_x8_u32_matches_scalar();
}