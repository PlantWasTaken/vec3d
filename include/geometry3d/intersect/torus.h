#ifndef GEOMETRY3D_INTERSECT_TORUS_H
#define GEOMETRY3D_INTERSECT_TORUS_H

#include <geometry3d/types.h>
#include <ray3d/types.h>

int torus3d_intersect_ray(torus3d torus, ray3d ray, float *t);

void torus3dx8_intersect_ray(
    const torus3dx8 *restrict torus,
    const ray3dx8 *restrict ray,
    int *restrict hit,
    float *restrict t
);

#endif
