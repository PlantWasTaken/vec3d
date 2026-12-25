#ifndef RENDERER3D_RENDER_H
#define RENDERER3D_RENDER_H

#include <renderer3d/image/types.h>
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

#endif