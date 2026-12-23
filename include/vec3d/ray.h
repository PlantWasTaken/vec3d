#ifndef RAY_H
#define RAY_H

#include "vec3d.h"

typedef struct {
    vec3dx8 origin;
    vec3dx8 direction;
} rayx8;


typedef struct {
    vec3d origin;
    vec3d direction;
} ray;

#endif