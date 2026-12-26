#ifndef GEOMETRY3D_INTERSECT_RECTANGLE_H
#define GEOMETRY3D_INTERSECT_RECTANGLE_H

#include <geometry3d/types.h>
#include <ray3d/types.h>

int rectangle3d_intersect_ray(rectangle3d rectangle, ray3d ray, float *t);

void rectangle3dx8_intersect_ray(
    const rectangle3dx8 *restrict rectangle,
    const ray3dx8 *restrict ray,
    int *restrict hit,
    float *restrict t
);

#endif
