#ifndef RENDERER3D_PATH_BOUNCE_H
#define RENDERER3D_PATH_BOUNCE_H

#include <renderer3d/path/types.h>
#include <renderer3d/random/types.h>
#include <renderer3d/scene/types.h>
#include <renderer3d/image/types.h>

void renderer3d_path_bounce(
    const scene *s,
    path *p,
    renderer3d_rng *rng,
    color background,
    uint32_t depth
);

void renderer3d_path_bounce_x8(
    const scene *s,
    pathx8 *p,
    renderer3d_rngx8 *rng,
    color background,
    uint32_t depth
);

#endif