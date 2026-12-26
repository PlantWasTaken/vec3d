#ifndef GEOMETRY3D_INTERSECT_DISK_H
#define GEOMETRY3D_INTERSECT_DISK_H

#include <geometry3d/types.h>
#include <ray3d/types.h>

int disk3d_intersect_ray(disk3d disk, ray3d ray, float *t);

void disk3dx8_intersect_ray(
    const disk3dx8 *restrict disk,
    const ray3dx8 *restrict ray,
    int *restrict hit,
    float *restrict t
);

#endif
