#ifndef GEOMETRY3D_TYPES_H
#define GEOMETRY3D_TYPES_H

#include <vec3d/types.h>

typedef struct {
    vec3d min;
    vec3d max;
} aabb3d;

typedef struct {
    vec3dx8 min;
    vec3dx8 max;
} aabb3dx8;

typedef struct {
    vec3d point;
    vec3d normal;
} plane3d;

typedef struct {
    vec3dx8 point;
    vec3dx8 normal;
} plane3dx8;

typedef struct {
    vec3d center;
    float radius;
} sphere3d;

typedef struct {
    vec3dx8 center;
    float radius[8];
} sphere3dx8;

#endif