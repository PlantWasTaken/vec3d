
#ifndef RENDERER3D_SHADOW_DIRECTIONAL_H
#define RENDERER3D_SHADOW_DIRECTIONAL_H

#include <renderer3d/scene/intersect.h>
#include <renderer3d/light/types.h>

/* Scalar */
int shadow_directional(
    const scene *scene,
    const hit_record *record,
    directional_light light
);

/* AVX2 x8 */
void shadow_directional_x8(
    const scene *restrict scene,
    const hit_recordx8 *restrict records,
    const directional_lightx8 *restrict light,
    int *restrict shadowed
);

#endif
