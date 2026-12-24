#ifndef TYPES_H
#define TYPES_H

//SIMD
typedef struct {
    float x[8];
    float y[8];
    float z[8];
} vec3dx8;

//SCALAR
typedef struct {
    float x;
    float y;
    float z;
} vec3d;

typedef struct {
    vec3dx8 origin;
    vec3dx8 direction;
} ray3dx8;

typedef struct {
    vec3d origin;
    vec3d direction;
} ray3d;

#endif