#ifndef GEOMETRY3D_INTERSECT_AABB_H
#define GEOMETRY3D_INTERSECT_AABB_H

#include <geometry3d/types.h>
#include <ray3d/types.h>

int aabb3d_intersect_ray(aabb3d box, ray3d ray, float *t);

void aabb3dx8_intersect_ray(
    const aabb3dx8 *restrict box,
    const ray3dx8 *restrict ray,
    int *restrict hit,
    float *restrict t
);

#endif
