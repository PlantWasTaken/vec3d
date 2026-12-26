#ifndef GEOMETRY3D_CYLINDER_H
#define GEOMETRY3D_CYLINDER_H

#include <geometry3d/types.h>
#include <vec3d/types.h>

float cylinder3d_area(cylinder3d shape);
void cylinder3dx8_area(const cylinder3dx8 *restrict shape, float r[8]);

float cylinder3d_volume(cylinder3d shape);
void cylinder3dx8_volume(const cylinder3dx8 *restrict shape, float r[8]);

#endif
