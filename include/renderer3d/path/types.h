#ifndef RENDERER3D_PATH_TYPES_H
#define RENDERER3D_PATH_TYPES_H

#include <ray3d/types.h>
#include <renderer3d/image/types.h>
#include <vec3d/types.h>

#include <stdint.h>

typedef struct {
    ray3d ray;
    color throughput;
    color radiance;
    vec3d previous_point;
    float previous_bsdf_pdf;
    uint32_t previous_delta;
    uint32_t active;
} path;

typedef struct {
    ray3dx8 rays;
    colorx8 throughput;
    colorx8 radiance;
    vec3dx8 previous_point;
    float previous_bsdf_pdf[8];
    uint32_t previous_delta[8];
    uint32_t active[8];
} pathx8;

#endif