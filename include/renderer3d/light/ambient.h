#ifndef RENDERER3D_LIGHT_AMBIENT_H
#define RENDERER3D_LIGHT_AMBIENT_H

#include <renderer3d/material/types.h>
#include <renderer3d/light/types.h>

color light_ambient(material material, color ambient);

void light_ambient_x8(
    const material *restrict materials,
    const colorx8 *restrict ambient,
    colorx8 *restrict output
);

#endif