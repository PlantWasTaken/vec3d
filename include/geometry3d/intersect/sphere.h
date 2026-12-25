#ifndef GEOMETRY3D_INTERSECT_SSPHERE_H
#define GEOMETRY3D_INTERSECT_SSPHERE_H

#include <geometry3d/types.h>
#include <ray3d/types.h>

// Ray-sphere intersection

int sphere3d_intersect_ray(sphere3d sphere, ray3d ray, float *t);

void sphere3dx8_intersect_ray(
    const sphere3dx8 *restrict sphere,
    const ray3dx8 *restrict ray,
    int *restrict hit,
    float *restrict t
);

#endif