#ifndef VEC3D_TYPES_H
#define VEC3D_TYPES_H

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

#endif