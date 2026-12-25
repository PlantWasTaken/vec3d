#ifndef CAMERA3D_GENERATE_RAYS_H
#define CAMERA3D_GENERATE_RAYS_H

#include <stdint.h>

#include <camera3d/types.h>
#include <ray3d/types.h>

ray3d camera3d_generate_ray(
    const camera3d *camera,
    uint32_t x,
    uint32_t y,
    uint32_t width,
    uint32_t height
);

ray3d camera3d_generate_ray_sample(
    const camera3d *camera,
    float x,
    float y,
    uint32_t width,
    uint32_t height
);

void camera3d_generate_rays_x8(
    const camera3d *camera,
    const uint32_t *restrict x,
    const uint32_t *restrict y,
    uint32_t width,
    uint32_t height,
    ray3dx8 *restrict output
);

void camera3d_generate_rays_sample_x8(
    const camera3d *camera,
    const float *restrict x,
    const float *restrict y,
    uint32_t width,
    uint32_t height,
    ray3dx8 *restrict output
);

#endif