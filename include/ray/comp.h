#ifndef VEC3D_COMP_H
#define VEC3D_COMP_H

#include <vec3d/types.h>
#include <vec3d/export.h>

VEC3D_EXPORT void assert_near(float actual, float expected);
VEC3D_EXPORT void check_vec3d(vec3d actual, vec3d expected);
VEC3D_EXPORT void check_vec3dx8(const vec3dx8 *actual, const vec3dx8 *expected);
VEC3D_EXPORT float clamp(float t);

#endif