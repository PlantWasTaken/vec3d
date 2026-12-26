#ifndef GEOMETRY3D_INTERSECT_QUAD_H
#define GEOMETRY3D_INTERSECT_QUAD_H

#include <geometry3d/types.h>
#include <ray3d/types.h>

int quad3d_intersect_ray(quad3d quad, ray3d ray, float *t);

void quad3dx8_intersect_ray(
    const quad3dx8 *restrict quad,
    const ray3dx8 *restrict ray,
    int *restrict hit,
    float *restrict t
);

#endif
