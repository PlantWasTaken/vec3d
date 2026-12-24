#ifndef ROTATION_H
#define ROTATION_H

#include <vec3d/export.h>
#include <vec3d/types.h>

VEC3D_EXPORT vec3d vec3d_rotate_x(vec3d v, float angle);
VEC3D_EXPORT void vec3dx8_rotate_x(const vec3dx8* restrict v, const float angle, vec3dx8* restrict r);

VEC3D_EXPORT vec3d vec3d_rotate_y(vec3d v, float angle);
VEC3D_EXPORT void vec3dx8_rotate_y(const vec3dx8* restrict v, const float angle, vec3dx8* restrict r);

VEC3D_EXPORT vec3d vec3d_rotate_y(vec3d v, float angle);
VEC3D_EXPORT void vec3dx8_rotate_y(const vec3dx8* restrict v, const float angle, vec3dx8* restrict r);

VEC3D_EXPORT vec3d vec3d_rotate_axis(vec3d v, vec3d axis, float angle);
VEC3D_EXPORT void vec3dx8_rotate_axis(const vec3dx8* restrict v, const vec3dx8* restrict axis, const float angle, const vec3dx8* restrict r);
#endif