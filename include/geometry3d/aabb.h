#ifndef GEOMETRY3D_AABB_H
#define GEOMETRY3D_AABB_H

#include <geometry3d/types.h>
#include <vec3d/types.h>

float aabb3d_area(aabb3d shape);
void aabb3dx8_area(const aabb3dx8 *restrict shape, float r[8]);

float aabb3d_volume(aabb3d shape);
void aabb3dx8_volume(const aabb3dx8 *restrict shape, float r[8]);

#endif
