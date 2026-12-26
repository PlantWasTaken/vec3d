#ifndef GEOMETRY3D_INTERSECT_CYLINDER_H
#define GEOMETRY3D_INTERSECT_CYLINDER_H

#include <geometry3d/types.h>
#include <ray3d/types.h>

int cylinder3d_intersect_ray(cylinder3d cylinder, ray3d ray, float *t);

void cylinder3dx8_intersect_ray(
    const cylinder3dx8 *restrict cylinder,
    const ray3dx8 *restrict ray,
    int *restrict hit,
    float *restrict t
);

#endif
