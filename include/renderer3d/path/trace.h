
#ifndef RENDERER3D_PATH_TRACE_H
#define RENDERER3D_PATH_TRACE_H

#include <stdint.h>

#include <renderer3d/path/types.h>
#include <renderer3d/random/types.h>
#include <renderer3d/scene/types.h>
#include <renderer3d/image/types.h>

void renderer3d_path_trace(
    const scene *s,
    path *p,
    renderer3d_rng *rng,
    color background,
    uint32_t max_depth
);

void renderer3d_path_trace_x8(
    const scene *s,
    pathx8 *p,
    renderer3d_rngx8 *rng,
    color background,
    uint32_t max_depth
);

#endif
