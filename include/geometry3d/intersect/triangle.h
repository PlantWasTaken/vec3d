#ifndef GEOMETRY3D_INTERSECT_TRIANGLE_H
#define GEOMETRY3D_INTERSECT_TRIANGLE_H

#include <geometry3d/types.h>
#include <ray3d/types.h>

int triangle3d_intersect_ray(triangle3d triangle, ray3d ray, float *t);

void triangle3dx8_intersect_ray(
    const triangle3dx8 *restrict triangle,
    const ray3dx8 *restrict ray,
    int *restrict hit,
    float *restrict t
);

#endif
