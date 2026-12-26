#ifndef GEOMETRY3D_INTERSECT_CAPSULE_H
#define GEOMETRY3D_INTERSECT_CAPSULE_H

#include <geometry3d/types.h>
#include <ray3d/types.h>

int capsule3d_intersect_ray(capsule3d capsule, ray3d ray, float *t);

void capsule3dx8_intersect_ray(
    const capsule3dx8 *restrict capsule,
    const ray3dx8 *restrict ray,
    int *restrict hit,
    float *restrict t
);

#endif
