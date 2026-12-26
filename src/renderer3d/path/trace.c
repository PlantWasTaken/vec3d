
#include <stdint.h>
#include <string.h>
#include <immintrin.h>

#include <renderer3d/path/trace.h>
#include <renderer3d/path/bounce.h>
#include <renderer3d/random/random.h>

#define PATH_RR_START_DEPTH 2U
#define PATH_RR_MIN_PROBABILITY 0.05f
#define PATH_RR_MAX_PROBABILITY 0.95f

static void renderer3d_path_russian_roulette(
    path *p,
    renderer3d_rng *rng
) {
    if (!p->active) {
        return;
    }

    float probability = p->throughput.r;

    if (p->throughput.g > probability) {
        probability = p->throughput.g;
    }

    if (p->throughput.b > probability) {
        probability = p->throughput.b;
    }

    if (probability <= 0.0f) {
        p->active = 0;
        return;
    }

    if (probability < PATH_RR_MIN_PROBABILITY) {
        probability = PATH_RR_MIN_PROBABILITY;
    } else if (probability > PATH_RR_MAX_PROBABILITY) {
        probability = PATH_RR_MAX_PROBABILITY;
    }

    if (renderer3d_rng_next_float(rng) >= probability) {
        p->active = 0;
        return;
    }

    p->throughput.r /= probability;
    p->throughput.g /= probability;
    p->throughput.b /= probability;
}

static void renderer3d_path_russian_roulette_x8(
    pathx8 *p,
    renderer3d_rngx8 *rng
) {
    const __m256 zero = _mm256_setzero_ps();
    const __m256 minimum = _mm256_set1_ps(
        PATH_RR_MIN_PROBABILITY
    );
    const __m256 maximum = _mm256_set1_ps(
        PATH_RR_MAX_PROBABILITY
    );

    const __m256 active_mask = _mm256_castsi256_ps(
        _mm256_setr_epi32(
            p->active[0] ? -1 : 0,
            p->active[1] ? -1 : 0,
            p->active[2] ? -1 : 0,
            p->active[3] ? -1 : 0,
            p->active[4] ? -1 : 0,
            p->active[5] ? -1 : 0,
            p->active[6] ? -1 : 0,
            p->active[7] ? -1 : 0
        )
    );

    __m256 probability = _mm256_max_ps(
        _mm256_loadu_ps(p->throughput.r),
        _mm256_max_ps(
            _mm256_loadu_ps(p->throughput.g),
            _mm256_loadu_ps(p->throughput.b)
        )
    );

    const __m256 positive_mask = _mm256_cmp_ps(
        probability,
        zero,
        _CMP_GT_OQ
    );

    const __m256 candidate_mask = _mm256_and_ps(
        active_mask,
        positive_mask
    );

    probability = _mm256_max_ps(
        minimum,
        _mm256_min_ps(maximum, probability)
    );

    // Generate one random number per lane.
    // Restore states for inactive and zero-throughput lanes.
    __m256i rng_state_before;
    memcpy(&rng_state_before, rng->state, sizeof(rng_state_before));

    float random[8];
    renderer3d_rng_next_float_x8(rng, random);

    __m256i rng_state_after;
    memcpy(&rng_state_after, rng->state, sizeof(rng_state_after));

    const __m256i rng_mask = _mm256_castps_si256(candidate_mask);

    const __m256i rng_state = _mm256_blendv_epi8(
        rng_state_before,
        rng_state_after,
        rng_mask
    );

    memcpy(rng->state, &rng_state, sizeof(rng_state));

    const __m256 survive_mask = _mm256_and_ps(
        candidate_mask,
        _mm256_cmp_ps(
            _mm256_loadu_ps(random),
            probability,
            _CMP_LT_OQ
        )
    );

    const __m256 throughput_r = _mm256_div_ps(
        _mm256_loadu_ps(p->throughput.r),
        probability
    );

    const __m256 throughput_g = _mm256_div_ps(
        _mm256_loadu_ps(p->throughput.g),
        probability
    );

    const __m256 throughput_b = _mm256_div_ps(
        _mm256_loadu_ps(p->throughput.b),
        probability
    );

    _mm256_storeu_ps(
        p->throughput.r,
        _mm256_blendv_ps(
            _mm256_loadu_ps(p->throughput.r),
            throughput_r,
            survive_mask
        )
    );

    _mm256_storeu_ps(
        p->throughput.g,
        _mm256_blendv_ps(
            _mm256_loadu_ps(p->throughput.g),
            throughput_g,
            survive_mask
        )
    );

    _mm256_storeu_ps(
        p->throughput.b,
        _mm256_blendv_ps(
            _mm256_loadu_ps(p->throughput.b),
            throughput_b,
            survive_mask
        )
    );

    const int survive_bits = _mm256_movemask_ps(survive_mask);

    for (int lane = 0; lane < 8; lane++) {
        p->active[lane] = (
            (survive_bits & (1 << lane)) != 0
        ) ? 1U : 0U;
    }
}

void renderer3d_path_trace(
    const scene *s,
    path *p,
    renderer3d_rng *rng,
    color background,
    uint32_t max_depth
) {
    for (uint32_t depth = 0; depth < max_depth; depth++) {
        if (!p->active) {
            break;
        }

        renderer3d_path_bounce(s, p, rng, background, depth);

        if (depth >= PATH_RR_START_DEPTH) {
            renderer3d_path_russian_roulette(p, rng);
        }
    }
}

void renderer3d_path_trace_x8(
    const scene *s,
    pathx8 *p,
    renderer3d_rngx8 *rng,
    color background,
    uint32_t max_depth
) {
    for (uint32_t depth = 0; depth < max_depth; depth++) {
        uint32_t active_count = 0;

        for (int lane = 0; lane < 8; lane++) {
            active_count += p->active[lane] != 0U;
        }

        if (active_count == 0U) {
            break;
        }

        renderer3d_path_bounce_x8(s, p, rng, background, depth);

        if (depth >= PATH_RR_START_DEPTH) {
            renderer3d_path_russian_roulette_x8(p, rng);
        }
    }
}
