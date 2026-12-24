#ifndef VEC3D_ARITHMETIC_H
#define VEC3D_ARITHMETIC_H

#include <vec3d/export.h>
#include <vec3d/types.h>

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

VEC3D_EXPORT vec3d vec3d_neg(vec3d v);
VEC3D_EXPORT void vec3dx8_neg(const vec3dx8* restrict v, vec3dx8* restrict r);

VEC3D_EXPORT vec3d vec3d_abs(vec3d v);
VEC3D_EXPORT void vec3dx8_abs(const vec3dx8* restrict v, vec3dx8* restrict r);

VEC3D_EXPORT vec3d vec3d_min(vec3d a, vec3d b);
VEC3D_EXPORT void vec3dx8_min(const vec3dx8* restrict a, const vec3dx8* restrict b, vec3dx8* restrict r);

VEC3D_EXPORT vec3d vec3d_max(vec3d a, vec3d b);
VEC3D_EXPORT void vec3dx8_max(const vec3dx8* restrict a, const vec3dx8* restrict b, vec3dx8* restrict r);

VEC3D_EXPORT vec3d vec3d_clamp(vec3d v, const float min, const float max);
VEC3D_EXPORT void vec3dx8_clamp(const vec3dx8* restrict v, const float min, const float max, vec3dx8* restrict r);

VEC3D_EXPORT float vec3d_angle(vec3d a, vec3d b);
VEC3D_EXPORT void vec3dx8_angle(const vec3dx8* restrict a, const vec3dx8* restrict b, float* restrict r);

#endif