#include <immintrin.h>
#include <string.h>

#include <renderer3d/random/random.h>

#define RNG_INCREMENT 0x9E3779B9U
#define RNG_MULTIPLIER_1 0x7FEB352DU
#define RNG_MULTIPLIER_2 0x846CA68BU

#define RNG_FLOAT_SCALE (1.0f / 16777216.0f)

static uint32_t renderer3d_rng_hash(uint32_t value) {
    value ^= value >> 16;
    value *= RNG_MULTIPLIER_1;
    value ^= value >> 15;
    value *= RNG_MULTIPLIER_2;
    value ^= value >> 16;

    return value;
}

static __m256i renderer3d_rng_next_u32x8_vector(
    renderer3d_rngx8 *rng
) {
    __m256i state;

    memcpy(&state, rng->state, sizeof(state));

    state = _mm256_add_epi32(
        state,
        _mm256_set1_epi32((int)RNG_INCREMENT)
    );

    memcpy(rng->state, &state, sizeof(state));

    __m256i value = _mm256_xor_si256(
        state,
        _mm256_srli_epi32(state, 16)
    );

    value = _mm256_mullo_epi32(
        value,
        _mm256_set1_epi32((int)RNG_MULTIPLIER_1)
    );

    value = _mm256_xor_si256(
        value,
        _mm256_srli_epi32(value, 15)
    );

    value = _mm256_mullo_epi32(
        value,
        _mm256_set1_epi32((int)RNG_MULTIPLIER_2)
    );

    return _mm256_xor_si256(
        value,
        _mm256_srli_epi32(value, 16)
    );
}

void renderer3d_rng_seed(renderer3d_rng *rng, uint32_t seed) {
    rng->state = seed;
}

uint32_t renderer3d_rng_next_u32(renderer3d_rng *rng) {
    rng->state += RNG_INCREMENT;

    return renderer3d_rng_hash(rng->state);
}

float renderer3d_rng_next_float(renderer3d_rng *rng) {
    const uint32_t value = renderer3d_rng_next_u32(rng);

    return (float)(value >> 8) * RNG_FLOAT_SCALE;
}

float renderer3d_rng_next_float_x8_lane(
    renderer3d_rngx8 *restrict rng,
    int lane
) {
    renderer3d_rng lane_rng;

    lane_rng.state = rng->state[lane];

    const float value = renderer3d_rng_next_float(&lane_rng);

    rng->state[lane] = lane_rng.state;

    return value;
}

void renderer3d_rng_seed_x8(
    renderer3d_rngx8 *rng,
    const uint32_t *restrict seeds
) {
    memcpy(rng->state, seeds, sizeof(rng->state));
}

void renderer3d_rng_next_u32_x8(
    renderer3d_rngx8 *restrict rng,
    uint32_t *restrict output
) {
    const __m256i value = renderer3d_rng_next_u32x8_vector(rng);

    memcpy(output, &value, sizeof(value));
}

void renderer3d_rng_next_float_x8(
    renderer3d_rngx8 *restrict rng,
    float *restrict output
) {
    __m256i value = renderer3d_rng_next_u32x8_vector(rng);

    value = _mm256_srli_epi32(value, 8);

    const __m256 random = _mm256_mul_ps(
        _mm256_cvtepi32_ps(value),
        _mm256_set1_ps(RNG_FLOAT_SCALE)
    );

    _mm256_storeu_ps(output, random);
}