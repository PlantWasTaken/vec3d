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
    uint32_t sample_index;
    uint32_t sample_count;
    uint32_t pixel_x;
    uint32_t pixel_y;
    uint32_t active;
} path;

typedef struct {
    ray3dx8 rays;
    colorx8 throughput;
    colorx8 radiance;
    vec3dx8 previous_point;
    float previous_bsdf_pdf[8];
    uint32_t previous_delta[8];
    uint32_t sample_index[8];
    uint32_t sample_count[8];
    uint32_t pixel_x[8];
    uint32_t pixel_y[8];
    vec3dx8 primary_normal;
    colorx8 primary_albedo;
    float primary_depth[8];
    uint32_t primary_material_type[8];
    uint32_t primary_hit[8];
    uint32_t active[8];
} pathx8;

#endif