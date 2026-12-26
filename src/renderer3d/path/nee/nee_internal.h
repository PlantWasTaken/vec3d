#ifndef RENDERER3D_PATH_NEE_INTERNAL_H
#define RENDERER3D_PATH_NEE_INTERNAL_H

#include <renderer3d/path/nee.h>
#include <rt2constants.h>

int renderer3d_path_light_visible(
    const scene *s,
    vec3d origin,
    vec3d target
);

void renderer3d_path_nee_apply(
    const scene *s,
    vec3d hit_point,
    vec3d normal,
    path *p,
    vec3d light_point,
    vec3d light_normal,
    color emission,
    float area,
    const material *mat
);

#endif
