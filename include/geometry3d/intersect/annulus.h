#ifndef GEOMETRY3D_INTERSECT_ANNULUS_H
#define GEOMETRY3D_INTERSECT_ANNULUS_H

#include <geometry3d/types.h>
#include <ray3d/types.h>

int annulus3d_intersect_ray(annulus3d annulus, ray3d ray, float *t);

void annulus3dx8_intersect_ray(
    const annulus3dx8 *restrict annulus,
    const ray3dx8 *restrict ray,
    int *restrict hit,
    float *restrict t
);

#endif
