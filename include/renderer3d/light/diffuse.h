#ifndef RENDERER3D_LIGHT_DIFFUSE_H
#define RENDERER3D_LIGHT_DIFFUSE_H

#include <renderer3d/material/types.h>
#include <renderer3d/light/types.h>
#include <vec3d/types.h>
#include <renderer3d/image/types.h>

color light_diffuse(
    material m,
    directional_light light,
    vec3d normal
);

void light_diffuse_x8(
    const material *restrict materials,
    const directional_lightx8 *restrict light,
    const vec3dx8 *restrict normal,
    colorx8 *restrict output
);

#endif