
#ifndef RENDERER3D_RENDER_H
#define RENDERER3D_RENDER_H

#include <stdint.h>

#include <renderer3d/image/types.h>
#include <renderer3d/image/guides.h>
#include <renderer3d/scene/types.h>
#include <camera3d/types.h>

void renderer3d_render(
    const scene *restrict scene,
    const camera3d *restrict camera,
    image *restrict output,
    color background,
    color ambient,
    uint32_t sample_count
);

void renderer3d_render_path(
    const scene *restrict scene,
    const camera3d *restrict camera,
    image *restrict output,
    color background,
    uint32_t sample_count,
    uint32_t max_depth
);

/* worker_count == 0 selects a count based on the available processors. */
void renderer3d_render_path_threads(
    const scene *restrict scene,
    const camera3d *restrict camera,
    image *restrict output,
    color background,
    uint32_t sample_count,
    uint32_t max_depth,
    uint32_t worker_count
);

void renderer3d_render_path_guided(
    const scene *restrict scene,
    const camera3d *restrict camera,
    image *restrict output,
    image_guides *restrict guides,
    color background,
    uint32_t sample_count,
    uint32_t max_depth
);

#endif
