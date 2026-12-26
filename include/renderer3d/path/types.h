#ifndef RENDERER3D_PATH_TYPES_H
#define RENDERER3D_PATH_TYPES_H

#include <ray3d/types.h>
#include <renderer3d/image/types.h>

#include <stdint.h>

typedef struct {
    ray3d ray;
    color throughput;
    color radiance;
    uint32_t active;
} path;

typedef struct {
    ray3dx8 rays;
    colorx8 throughput;
    colorx8 radiance;
    uint32_t active[8];
} pathx8;

#endif