#ifndef VEC3D_ARITHMETIC_H
#define VEC3D_ARITHMETIC_H

#include <vec3d/export.h>
#include <vec3d/vec3d.h>

VEC3D_EXPORT vec3d vec3d_add(vec3d a, vec3d b);
VEC3D_EXPORT vec3d vec3d_sub(vec3d a, vec3d b);
VEC3D_EXPORT vec3d vec3d_mul(vec3d a, vec3d b);
VEC3D_EXPORT vec3d vec3d_div(vec3d a, vec3d b);

VEC3D_EXPORT void vec3dx8_add(const vec3dx8* restrict a, const vec3dx8* restrict b, vec3dx8* restrict r);
VEC3D_EXPORT void vec3dx8_sub(const vec3dx8* restrict a, const vec3dx8* restrict b, vec3dx8* restrict r);
VEC3D_EXPORT void vec3dx8_mul(const vec3dx8* restrict a, const vec3dx8* restrict b, vec3dx8* restrict r);
VEC3D_EXPORT void vec3dx8_div(const vec3dx8* restrict a, const vec3dx8* restrict b, vec3dx8* restrict r);

VEC3D_EXPORT vec3d vec3d_scale(vec3d v, float s);
VEC3D_EXPORT void vec3dx8_scale(const vec3dx8* restrict v, const float s, vec3dx8* restrict r);



#endif