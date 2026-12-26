#ifndef RENDERER3D_MATERIAL_SCATTER_H
#define RENDERER3D_MATERIAL_SCATTER_H

#include <renderer3d/material/types.h>
#include <renderer3d/image/types.h>
#include <vec3d/types.h>

vec3d material_scatter_diffuse(
    material m,
    vec3d normal,
    vec3d random,
    color *attenuation
);

void material_scatter_diffuse_x8(
    const material *restrict materials,
    const vec3dx8 *restrict normals,
    const vec3dx8 *restrict random,
    vec3dx8 *restrict directions,
    colorx8 *restrict attenuation
);

#endif