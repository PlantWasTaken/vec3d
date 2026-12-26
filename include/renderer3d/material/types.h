#ifndef RENDERER3D_MATERIAL_TYPES_H
#define RENDERER3D_MATERIAL_TYPES_H

#include <renderer3d/image/types.h>

typedef enum {
    MATERIAL_DIFFUSE = 0,
    MATERIAL_DIELECTRIC = 1
} material_type;

typedef struct {
    color albedo;
    color emission;
    material_type type;
    float ior;
} material;

#endif
