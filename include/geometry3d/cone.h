#ifndef GEOMETRY3D_CONE_H
#define GEOMETRY3D_CONE_H

#include <geometry3d/types.h>
#include <vec3d/types.h>

float cone3d_area(cone3d shape);
void cone3dx8_area(const cone3dx8 *restrict shape, float r[8]);

float cone3d_volume(cone3d shape);
void cone3dx8_volume(const cone3dx8 *restrict shape, float r[8]);

#endif
