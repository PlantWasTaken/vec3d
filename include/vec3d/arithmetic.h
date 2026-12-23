#ifndef VEC3D_ARITHMETIC_H
#define VEC3D_ARITHMETIC_H

#include <vec3d/export.h>
#include <vec3d.h>

VEC3D_EXPORT inline vec3d vec3d_add(vec3d a, vec3d b);
VEC3D_EXPORT inline vec3d vec3d_sub(vec3d a, vec3d b);
VEC3D_EXPORT inline vec3d vec3d_mul(vec3d a, vec3d b);
VEC3D_EXPORT inline vec3d vec3d_div(vec3d a, vec3d b);

VEC3D_EXPORT inline void vec3dx8_add(vec3dx8 a, vec3dx8 b, vec3dx8 r);
VEC3D_EXPORT inline void vec3dx8_sub(vec3dx8 a, vec3dx8 b, vec3dx8 r);
VEC3D_EXPORT inline void vec3dx8_mul(vec3dx8 a, vec3dx8 b, vec3dx8 r);
VEC3D_EXPORT inline void vec3dx8_div(vec3dx8 a, vec3dx8 b, vec3dx8 r);

//VEC3D_EXPORT float o_fmaf(float a, float b, float c);
//VEC3D_EXPORT float o_absf(float x);
//
//VEC3D_EXPORT float o_sqrtf(float x);
//VEC3D_EXPORT float o_rsqrtf(float x);
//VEC3D_EXPORT float o_rsqrtf_fast(float x);
//VEC3D_EXPORT float o_cbrtf(float x);
//
//VEC3D_EXPORT float o_minf(float a, float b);
//VEC3D_EXPORT float o_maxf(float a, float b);

#endif