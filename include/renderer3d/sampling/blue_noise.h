#ifndef RENDERER3D_SAMPLING_BLUE_NOISE_H
#define RENDERER3D_SAMPLING_BLUE_NOISE_H

#include <stdint.h>
#include <vec3d/types.h>

vec3d renderer3d_blue_noise_sample3d(
    uint32_t sample_index,
    uint32_t sample_count,
    uint32_t pixel_x,
    uint32_t pixel_y,
    uint32_t dimension
);

void renderer3d_blue_noise_sample3d_x8(
    const uint32_t *restrict sample_indices,
    const uint32_t *restrict sample_counts,
    const uint32_t *restrict pixel_x,
    const uint32_t *restrict pixel_y,
    uint32_t dimension,
    vec3dx8 *restrict samples
);

#endif
