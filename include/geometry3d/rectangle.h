#ifndef GEOMETRY3D_RECTANGLE_H
#define GEOMETRY3D_RECTANGLE_H

#include <geometry3d/types.h>
#include <vec3d/types.h>

float rectangle3d_area(rectangle3d shape);
void rectangle3dx8_area(const rectangle3dx8 *restrict shape, float r[8]);

float rectangle3d_volume(rectangle3d shape);
void rectangle3dx8_volume(const rectangle3dx8 *restrict shape, float r[8]);

#endif
