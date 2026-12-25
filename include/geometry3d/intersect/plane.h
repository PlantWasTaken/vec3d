#ifndef GEOMETRY3D_INTERSECT_PLANE_H
#define GEOMETRY3D_INTERSECT_PLANE_H

#include <geometry3d/types.h>
#include <ray3d/types.h>

// Ray-plane intersection

int plane3d_intersect_ray(plane3d plane, ray3d ray, float *t);

void plane3dx8_intersect_ray(
    const plane3dx8 *restrict plane,
    const ray3dx8 *restrict ray,
    int *restrict hit,
    float *restrict t
);

#endif