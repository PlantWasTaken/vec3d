#ifndef GEOMETRY3D_TYPES_H
#define GEOMETRY3D_TYPES_H

#include <vec3d/types.h>

// SCALAR
typedef struct {
    vec3d min;
    vec3d max;
} aabb3d;

// SIMD (8 boxes)
typedef struct {
    vec3dx8 min;
    vec3dx8 max;
} aabb3dx8;

#endif