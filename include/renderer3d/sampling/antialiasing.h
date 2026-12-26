#ifndef RENDERER3D_SAMPLING_ANTIALIASING_H
#define RENDERER3D_SAMPLING_ANTIALIASING_H

#include <stdint.h>

#include <vec3d/types.h>

/* Scalar sample offset. */
vec3d antialiasing_sample(uint32_t sample_index, uint32_t sample_count);

/* AVX2: eight independent sample indices and counts. */
void antialiasing_sample_x8(
    const uint32_t *restrict sample_indices,
    const uint32_t *restrict sample_counts,
    vec3dx8 *restrict offsets
);

/* Blue-noise rotated, stratified subpixel offsets. */
vec3d antialiasing_sample_blue_noise(
    uint32_t sample_index,
    uint32_t sample_count,
    uint32_t pixel_x,
    uint32_t pixel_y
);

void antialiasing_sample_blue_noise_x8(
    const uint32_t *restrict sample_indices,
    const uint32_t *restrict sample_counts,
    const uint32_t *restrict pixel_x,
    const uint32_t *restrict pixel_y,
    vec3dx8 *restrict offsets
);

#endif