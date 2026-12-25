#ifndef VEC3D_COMP_H
#define VEC3D_COMP_H

#include <vec3d/types.h>

void assert_near(float actual, float expected);
void check_vec3d(vec3d actual, vec3d expected);
void check_vec3dx8(const vec3dx8 *actual, const vec3dx8 *expected);
float clamp(float t);

#endif