#ifndef RAY3D_TYPES_H
#define RAY3D_TYPES_H

#include <vec3d/types.h>

typedef struct {
    vec3dx8 origin;
    vec3dx8 direction;
} ray3dx8;

typedef struct {
    vec3d origin;
    vec3d direction;
} ray3d;

#endif