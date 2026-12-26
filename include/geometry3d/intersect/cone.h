#ifndef GEOMETRY3D_INTERSECT_CONE_H
#define GEOMETRY3D_INTERSECT_CONE_H

#include <geometry3d/types.h>
#include <ray3d/types.h>

int cone3d_intersect_ray(cone3d cone, ray3d ray, float *t);

void cone3dx8_intersect_ray(
    const cone3dx8 *restrict cone,
    const ray3dx8 *restrict ray,
    int *restrict hit,
    float *restrict t
);

#endif
