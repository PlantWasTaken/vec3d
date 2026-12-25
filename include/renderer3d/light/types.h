#ifndef RENDERER3D_LIGHT_TYPES_H
#define RENDERER3D_LIGHT_TYPES_H

#include <vec3d/types.h>
#include <renderer3d/image/types.h>

typedef struct {
    vec3d direction;
    color c;
} directional_light;

typedef struct {
    vec3dx8 direction;
    colorx8 c;
} directional_lightx8;

#endif