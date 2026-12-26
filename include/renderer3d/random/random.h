#ifndef RENDERER3D_RANDOM_RANDOM_H
#define RENDERER3D_RANDOM_RANDOM_H

#include <renderer3d/random/types.h>

void renderer3d_rng_seed(renderer3d_rng *rng, uint32_t seed);
uint32_t renderer3d_rng_next_u32(renderer3d_rng *rng);
float renderer3d_rng_next_float(renderer3d_rng *rng);
float renderer3d_rng_next_float_x8_lane(
    renderer3d_rngx8 *restrict rng,
    int lane
);

void renderer3d_rng_seed_x8(
    renderer3d_rngx8 *rng,
    const uint32_t *restrict seeds
);

void renderer3d_rng_next_float_x8(
    renderer3d_rngx8 *restrict rng,
    float *restrict output
);

void renderer3d_rng_next_u32_x8(
    renderer3d_rngx8 *restrict rng,
    uint32_t *restrict output
);

#endif